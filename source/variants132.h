#ifndef VARIANTS132_H
#define VARIANTS132_H
/* Completion ordinal 0 is original; subsequent ordinals cycle 8 colours,
   then double rings. Counts remain in the existing checkpoint ledger. */
static unsigned variant132(unsigned ordinal){return ordinal?1+(ordinal-1)%16:0;}
static unsigned variant_color132(unsigned v){static const unsigned colors[]={0x78d5b2,0xff7878,0x70caff,0xf2d36a,0xc69aff,0xffa766,0x9ae878,0xe9a9da};return colors[(v?v-1:0)%8];}
#endif
