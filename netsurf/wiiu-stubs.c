/* Minimal POSIX compatibility stubs for the experimental NetSurf cross-link.
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * newlib/WUT does not provide POSIX alarm(). libmbedcrypto's timing.o
 * references it from mbedtls_set_alarm(), which is pulled in by libcurl's
 * mbedTLS backend. The stub only lets the experimental frontend link; it does
 * not implement alarm-based timing, so this must be revisited before relying
 * on mbedTLS alarm timers.
 */
unsigned int alarm(unsigned int seconds)
{
	(void)seconds;
	return 0;
}
