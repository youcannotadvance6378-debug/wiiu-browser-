# Wii U Browser

> Experimental lightweight web browser for Wii U, designed to display console-friendly pages and reduce ads and unnecessary content. Homebrew project in development.

The goal is to make a small set of useful web experiences more practical on the Wii U GamePad by keeping the interface simple and avoiding unnecessary page weight. This is a homebrew project and an early prototype, not a replacement for a modern desktop browser.

## Project goals

- Build a native Wii U application with a GamePad-friendly interface.
- Explore a deliberately small, memory-conscious way to display useful web content.
- Offer a mobile-style User-Agent where it helps sites return simpler layouts.
- Support optional page simplification through a proxy running on the user's own computer or local network.
- Document AdGuard DNS as a network-level option for blocking many ad and tracking domains.

## Important limitations

Changing the User-Agent only changes how a website responds. It does not add modern HTML, CSS, JavaScript, TLS, or media support to the Wii U.

AdGuard DNS is configured on the Wii U network connection or router, not embedded as a DNS service in this app. DNS filtering can prevent requests to many known ad and tracking domains, but it cannot block every ad or guarantee lower memory use. Some ads are served from the same domain as the page content.

A general-purpose modern browser engine is far beyond the scope of a small Wii U homebrew project. The initial target should be a lightweight client for simple pages and selected services, with a local simplification proxy as an optional experiment. A proxy may see browsing requests, so it should be self-hosted and used only with services the user trusts.

## Development status

This repository is at the project-definition stage. No browser implementation or installable Wii U build is available yet.

## Planned milestones

1. Set up a Wii U homebrew project using devkitPro and WUT, then build a minimal launchable app.
2. Create a responsive two-screen/GamePad-first interface with URL entry, navigation, and readable text.
3. Prototype fetching and displaying a deliberately limited subset of web content.
4. Add a configurable mobile-style User-Agent and report when a site cannot be rendered.
5. Evaluate an optional self-hosted page simplification proxy for sites that are too heavy for the console.
6. Document AdGuard DNS setup as a separate network configuration option.

Milestones are exploratory and may change as hardware and library constraints become clear.

## Building

Development requires the devkitPro Wii U toolchain. Follow the official [devkitPro getting started guide](https://devkitpro.org/wiki/Getting_Started), then install the Wii U development packages as described by [WUT](https://github.com/devkitPro/wut). The WUT repository documents the `wiiu-dev` package group.

Build instructions will be added when the first application scaffold is committed.

## Contributing

Please open an issue before starting a large feature so its feasibility and scope can be discussed. Small documentation fixes and focused experiments are welcome.

## License

No license has been selected yet. Until one is added, all rights are reserved by default; do not assume the code can be redistributed or modified.
