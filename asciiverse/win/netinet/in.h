/* Asciiverse, Windows only: the byte-order calls, without Winsock.
   Windows runs little-endian on x64 and ARM64, so network order is the
   bytes reversed. */
#ifndef AV_NETINET_IN_H
#define AV_NETINET_IN_H
#include <stdint.h>
static inline uint32_t av_bswap32(uint32_t x)
{
	return (x >> 24) | ((x >> 8) & 0xff00) | ((x << 8) & 0xff0000) | (x << 24);
}
static inline uint16_t av_bswap16(uint16_t x)
{
	return (uint16_t)((x >> 8) | (x << 8));
}
#define htonl(x) av_bswap32((uint32_t)(x))
#define ntohl(x) av_bswap32((uint32_t)(x))
#define htons(x) av_bswap16((uint16_t)(x))
#define ntohs(x) av_bswap16((uint16_t)(x))
#endif
