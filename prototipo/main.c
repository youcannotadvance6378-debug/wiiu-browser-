/* Prototipo de interfaz para un navegador en Wii U (SDL2).
 * No usa NetSurf ni red: las paginas estan escritas en este archivo.
 * SPDX-License-Identifier: GPL-2.0-only */
#include <SDL.h>
#include <stdio.h>
#include <string.h>
#include "font.h"

#ifndef __WIIU__
#define SDL_WINDOW_WIIU_TV_ONLY 0
#define SDL_WINDOW_WIIU_GAMEPAD_ONLY 0
#define SDL_WINDOW_WIIU_PREVENT_SWAP 0
#endif

#define BAR 64      /* barra superior */
#define FOOT 34     /* barra inferior */

typedef struct { SDL_Window *win; SDL_Renderer *r; SDL_Texture *font; int w, h; } Screen;
typedef struct { char type; const char *text; int target; } Block; /* H titulo, P texto, L enlace */
typedef struct { const char *url; Block b[12]; } Page;

static const Page PAGES[] = {
 {"inicio:portada", {
  {'H',"Navegador Wii U (prototipo)",0},
  {'P',"Esta es una página de prueba guardada dentro del programa. Todavía no carga nada de internet.",0},
  {'L',"Cómo se usan los controles",1},
  {'L',"Página larga para probar el desplazamiento",2},
  {'P',"Toca un enlace en el GamePad, o elígelo con la cruceta y pulsa A.",0},
 }},
 {"inicio:controles", {
  {'H',"Controles",0},
  {'P',"Cruceta arriba y abajo: elegir enlace. A: abrir. B: atrás. R: adelante.",0},
  {'P',"Palanca izquierda o arrastrar con el dedo: desplazar la página.",0},
  {'P',"X: escribir una dirección. L y ZL: reducir y ampliar el texto. +: salir a la portada.",0},
  {'P',"HOME: menú de la consola.",0},
  {'L',"Volver a la portada",0},
 }},
 {"inicio:larga", {
  {'H',"Página larga",0},
  {'P',"Sirve para comprobar si el desplazamiento se siente fluido en la televisión y en el GamePad.",0},
  {'P',"Párrafo 1. El texto se ajusta solo al ancho de cada pantalla, así que las líneas cortan en sitios distintos.",0},
  {'P',"Párrafo 2. Prueba a ampliar el texto y comprueba desde qué tamaño se lee cómodo desde el sofá.",0},
  {'P',"Párrafo 3. Arrastra despacio y después rápido. Un toque sin arrastrar sobre un enlace lo abre.",0},
  {'P',"Párrafo 4. Pulsa el menú HOME, vuelve al programa y mira si la imagen reaparece bien.",0},
  {'P',"Párrafo 5. Apaga y enciende el GamePad si quieres ver cómo reacciona el programa.",0},
  {'P',"Párrafo 6. Fin de la prueba.",0},
  {'L',"Volver a la portada",0},
 }},
};
#define NPAGES ((int)(sizeof PAGES / sizeof PAGES[0]))

static int hist[64], nhist = 1, pos = 0, scroll = 0, sel = 0, zoom = 1;
static char address[256] = "inicio:portada", status[128] = "Listo";
static int unknown = 0;                /* se pidio una direccion que no existe */
static SDL_Rect links[12]; static int linkTo[12], nlinks = 0, content_h = 0;

static int text_px(const Screen *s) { static const int z[] = {14, 20, 26}; return s->w > 1000 ? z[zoom] * 3 / 2 : z[zoom]; }

static void rect(Screen *s, int x, int y, int w, int h, Uint32 c) {
    SDL_Rect q = {x, y, w, h};
    SDL_SetRenderDrawColor(s->r, c >> 16, c >> 8 & 255, c & 255, 255);
    SDL_RenderFillRect(s->r, &q);
}

/* Dibuja texto UTF-8 (hasta U+00FF); px = alto de linea */
static void text(Screen *s, int x, int y, int px, Uint32 c, const char *t, int n) {
    const unsigned char *p = (const unsigned char *)t, *end = p + (n < 0 ? (int)strlen(t) : n);
    SDL_SetTextureColorMod(s->font, c >> 16, c >> 8 & 255, c & 255);
    while (p < end) {
        int ch = *p++;
        if (ch >= 0x80) {
            if ((ch == 0xC2 || ch == 0xC3) && p < end) ch = ((ch & 3) << 6) | (*p++ & 63);
            else { while (p < end && (*p & 0xC0) == 0x80) p++; ch = '?'; }
        }
        SDL_Rect src = {(ch % 16) * GW, (ch / 16) * GH, GW, GH}, dst = {x, y, px / 2, px};
        SDL_RenderCopy(s->r, s->font, &src, &dst);
        x += px / 2;
    }
}

/* Texto con ajuste de linea; devuelve la altura usada */
static int wrap(Screen *s, int x, int y, int width, int px, Uint32 c, const char *t) {
    int max = width / (px / 2), used = 0;
    while (*t) {
        const char *p = t, *brk = NULL; int cols = 0;
        while (*p && cols < max) {
            if (*p == ' ') brk = p;
            p++; while ((*p & 0xC0) == 0x80) p++;
            cols++;
        }
        const char *end = (*p && *p != ' ' && brk) ? brk : p;
        text(s, x, y + used, px, c, t, (int)(end - t));
        used += px + px / 5;
        t = end; while (*t == ' ') t++;
    }
    return used;
}

static void draw_page(Screen *s, int touchable) {
    int px = text_px(s), m = s->w / 20, y = BAR + 16 - scroll, n = 0;
    rect(s, 0, 0, s->w, s->h, 0xFFFFFF);
    if (unknown) {
        y += wrap(s, m, y, s->w - 2 * m, px * 3 / 2, 0x202124, "Sin conexión a internet") + px;
        wrap(s, m, y, s->w - 2 * m, px, 0x5F6368, "Este prototipo todavía no descarga páginas. Pulsa B para volver.");
    } else for (const Block *b = PAGES[hist[pos]].b; b->type; b++) {
        if (b->type == 'H') y += wrap(s, m, y, s->w - 2 * m, px * 3 / 2, 0x202124, b->text) + px;
        else if (b->type == 'P') y += wrap(s, m, y, s->w - 2 * m, px, 0x3C4043, b->text) + px;
        else {
            SDL_Rect q = {m - 8, y - 4, s->w - 2 * m + 16, 0};
            if (n == sel) rect(s, q.x, q.y, 5, px + 8, 0xF29900);
            int h = wrap(s, m, y, s->w - 2 * m, px, 0x1A0DAB, b->text);
            rect(s, m, y + h - 3, SDL_min(s->w - 2 * m, (int)SDL_utf8strlen(b->text) * (px / 2)), 2, 0x1A0DAB);
            q.h = h + 8;
            if (touchable) { links[n] = q; linkTo[n] = b->target; }
            n++; y += h + px;
        }
    }
    if (touchable) { nlinks = n; content_h = y + scroll - BAR; }
}

static const struct { const char *label; int x, w; } BUTTONS[] = {
    {"<", 8, 56}, {">", 72, 56}, {"Inicio", 136, 96}, {"A-", 668, 56}, {"A+", 732, 56}, {"X", 796, 50}};

static void draw_gamepad(Screen *s) {
    draw_page(s, 1);
    rect(s, 0, 0, s->w, BAR, 0x263238);
    for (int i = 0; i < 6; i++) {
        rect(s, BUTTONS[i].x, 8, BUTTONS[i].w, 48, 0x455A64);
        text(s, BUTTONS[i].x + (BUTTONS[i].w - (int)strlen(BUTTONS[i].label) * 12) / 2, 20, 24, 0xFFFFFF, BUTTONS[i].label, -1);
    }
    rect(s, 240, 8, 420, 48, 0xFFFFFF);
    text(s, 250, 22, 20, 0x202124, address, (int)SDL_min(strlen(address), 40));
    rect(s, 0, s->h - FOOT, s->w, FOOT, 0xECEFF1);
    text(s, 10, s->h - FOOT + 8, 18, 0x37474F, status, -1);
}

static void draw_tv(Screen *s) {
    draw_page(s, 0);
    rect(s, 0, 0, s->w, BAR, 0x263238);
    text(s, 24, 16, 32, 0xFFFFFF, address, (int)SDL_min(strlen(address), 70));
    rect(s, 0, s->h - FOOT, s->w, FOOT, 0xECEFF1);
    text(s, 24, s->h - FOOT + 6, 22, 0x37474F, "A abrir   B atrás   R adelante   X dirección   L/ZL tamaño   + portada", -1);
}

static void reset_view(void) {
    scroll = 0; sel = 0;
    snprintf(address, sizeof address, "%s", PAGES[hist[pos]].url);
    unknown = 0;
}
static void go(int page) {
    if (pos < 63) pos++; else memmove(hist, hist + 1, 63 * sizeof *hist);
    hist[pos] = page; nhist = pos + 1; reset_view();
}
static void back(void) { if (unknown) reset_view(); else if (pos > 0) { pos--; reset_view(); } }
static void forward(void) { if (pos + 1 < nhist) { pos++; reset_view(); } }
static void navigate(const char *url) {
    for (int i = 0; i < NPAGES; i++)
        if (!strcmp(url, PAGES[i].url)) { go(i); return; }
    snprintf(address, sizeof address, "%s", url);
    unknown = 1; scroll = 0;
}
static void set_zoom(int d) { zoom = SDL_max(0, SDL_min(2, zoom + d)); scroll = 0; }

static void tap(int x, int y) {
    if (y < BAR) {
        if (x >= 240 && x < 660) { SDL_StartTextInput(); return; }
        for (int i = 0; i < 6; i++) if (x >= BUTTONS[i].x && x < BUTTONS[i].x + BUTTONS[i].w) {
            if (i == 0) back(); else if (i == 1) forward(); else if (i == 2) go(0);
            else if (i == 3) set_zoom(-1); else if (i == 4) set_zoom(1); else SDL_StartTextInput();
        }
        return;
    }
    SDL_Point p = {x, y};
    for (int i = 0; i < nlinks && !unknown; i++)
        if (SDL_PointInRect(&p, &links[i])) { go(linkTo[i]); return; }
}

static int open_screen(Screen *s, const char *name, int w, int h, Uint32 flags) {
    s->w = w; s->h = h;
    s->win = SDL_CreateWindow(name, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, w, h, flags);
    s->r = s->win ? SDL_CreateRenderer(s->win, -1, 0) : NULL;
    if (!s->r) return 0;
    SDL_Surface *img = SDL_CreateRGBSurfaceWithFormat(0, 16 * GW, 16 * GH, 32, SDL_PIXELFORMAT_RGBA32);
    if (!img) return 0;
    for (int c = 0; c < 256; c++) for (int y = 0; y < GH; y++) for (int x = 0; x < GW; x++) {
        Uint32 *px = (Uint32 *)((Uint8 *)img->pixels + ((c / 16) * GH + y) * img->pitch) + (c % 16) * GW + x;
        *px = SDL_MapRGBA(img->format, 255, 255, 255, FONT[c][y] >> x & 1 ? 255 : 0);
    }
    s->font = SDL_CreateTextureFromSurface(s->r, img);
    SDL_FreeSurface(img);
    if (!s->font) return 0;
    SDL_SetTextureBlendMode(s->font, SDL_BLENDMODE_BLEND);
    return 1;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) return 1;

    Screen tv = {0}, pad = {0};
    /* El GamePad se crea el ultimo: asi recibe el teclado y es quien intercambia los buffers */
    if (!open_screen(&tv, "TV", 1280, 720, SDL_WINDOW_WIIU_TV_ONLY | SDL_WINDOW_WIIU_PREVENT_SWAP) ||
        !open_screen(&pad, "GamePad", 854, 480, SDL_WINDOW_WIIU_GAMEPAD_ONLY)) {
        SDL_Log("Error: %s", SDL_GetError()); SDL_Quit(); return 1;
    }
    SDL_StopTextInput();

    int run = 1, touching = 0, dragged = 0, sy = 0, ly = 0, kb_seen = 0;
    char typed[256] = "";
    while (run) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) run = 0;
            else if (e.type == SDL_CONTROLLERDEVICEADDED) SDL_GameControllerOpen(e.cdevice.which);
            else if (e.type == SDL_CONTROLLERBUTTONDOWN) {
                int b = e.cbutton.button;
                snprintf(status, sizeof status, "Botón: %s", SDL_GameControllerGetStringForButton(b));
                if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN && nlinks) sel = (sel + 1) % nlinks;
                if (b == SDL_CONTROLLER_BUTTON_DPAD_UP && nlinks) sel = (sel + nlinks - 1) % nlinks;
                if ((b == SDL_CONTROLLER_BUTTON_DPAD_DOWN || b == SDL_CONTROLLER_BUTTON_DPAD_UP) && nlinks && !unknown) {
                    int y = links[sel].y;   /* llevar el enlace elegido a la vista */
                    if (y < BAR || y + links[sel].h > pad.h - FOOT) scroll += y - pad.h / 2;
                }
                if (b == SDL_CONTROLLER_BUTTON_A && sel < nlinks && !unknown) go(linkTo[sel]);
                if (b == SDL_CONTROLLER_BUTTON_B) back();
                if (b == SDL_CONTROLLER_BUTTON_X) SDL_StartTextInput();
                if (b == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) forward();
                if (b == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) set_zoom(-1);
                if (b == SDL_CONTROLLER_BUTTON_START) go(0);
            } else if (e.type == SDL_CONTROLLERAXISMOTION && e.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT) {
                static int held = 0;
                if (e.caxis.value > 16000 && !held) set_zoom(1);
                held = e.caxis.value > 16000;
            } else if (e.type == SDL_FINGERDOWN) {
                touching = 1; dragged = 0;
                sy = ly = (int)(e.tfinger.y * pad.h);
                snprintf(status, sizeof status, "Toque: %d, %d", (int)(e.tfinger.x * pad.w), sy);
            } else if (e.type == SDL_FINGERMOTION && touching) {
                int y = (int)(e.tfinger.y * pad.h);
                if (SDL_abs(y - sy) > 12) dragged = 1;
                if (dragged) scroll -= y - ly;
                ly = y;
            } else if (e.type == SDL_FINGERUP && touching) {
                touching = 0;
                if (!dragged) tap((int)(e.tfinger.x * pad.w), (int)(e.tfinger.y * pad.h));
            } else if (e.type == SDL_TEXTINPUT) {
                SDL_strlcat(typed, e.text.text, sizeof typed);
            }
#ifndef __WIIU__
            else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN && typed[0]) {
                navigate(typed); typed[0] = 0; SDL_StopTextInput();
            }
#endif
        }
#ifdef __WIIU__
        /* El teclado de la consola entrega todo el texto de una vez al aceptar */
        int shown = SDL_IsScreenKeyboardShown(pad.win);
        if (typed[0]) { navigate(typed); typed[0] = 0; SDL_StopTextInput(); kb_seen = 0; }
        else if (shown) kb_seen = 1;
        else if (kb_seen) { SDL_StopTextInput(); kb_seen = 0; }
#else
        (void)kb_seen;
#endif
        SDL_GameController *gc = SDL_GameControllerFromPlayerIndex(0);
        if (gc) {
            int v = SDL_GameControllerGetAxis(gc, SDL_CONTROLLER_AXIS_LEFTY);
            if (SDL_abs(v) > 8000) scroll += v / 2000;
        }
        draw_gamepad(&pad);
        int max = SDL_max(0, content_h - (pad.h - BAR - FOOT));
        scroll = SDL_max(0, SDL_min(scroll, max));
        /* La TV muestra la misma posicion relativa que el GamePad */
        int keep = scroll;
        scroll = keep * 3 / 2;   /* la TV es 1,5 veces mas grande */
        draw_tv(&tv);
        scroll = keep;
        SDL_RenderPresent(tv.r);
        SDL_RenderPresent(pad.r);
#ifndef __WIIU__
        if (SDL_getenv("SHOT")) {
            SDL_Surface *o = SDL_CreateRGBSurfaceWithFormat(0, pad.w, pad.h, 32, SDL_PIXELFORMAT_RGBA32);
            draw_gamepad(&pad);
            SDL_RenderReadPixels(pad.r, NULL, o->format->format, o->pixels, o->pitch);
            SDL_SaveBMP(o, SDL_getenv("SHOT")); SDL_FreeSurface(o); run = 0;
        }
#endif
        SDL_Delay(8);
    }
    SDL_DestroyTexture(tv.font); SDL_DestroyTexture(pad.font);
    SDL_DestroyRenderer(tv.r); SDL_DestroyRenderer(pad.r);
    SDL_DestroyWindow(tv.win); SDL_DestroyWindow(pad.win);
    SDL_Quit();
    return 0;
}
