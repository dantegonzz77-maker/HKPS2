#ifndef HKPS2_MEMORY_BUDGET_H
#define HKPS2_MEMORY_BUDGET_H

/* PlayStation 2 Emotion Engine main RAM budget. GS VRAM and IOP RAM are
 * separate physical memories and are not included in this 32 MiB figure. */
#define HK_EE_RAM_BYTES          (32u * 1024u * 1024u)

/* Hard design reservations. These are ceilings, not measured usage. */
#define HK_BUDGET_CODE_STATIC    (6u * 1024u * 1024u)
#define HK_BUDGET_GAME_STATE     (1u * 1024u * 1024u)
#define HK_BUDGET_ACTIVE_ROOM    (2u * 1024u * 1024u)
#define HK_BUDGET_DECODE_SCRATCH (1u * 1024u * 1024u)
#define HK_BUDGET_STREAM_CACHE   (2u * 1024u * 1024u)
#define HK_BUDGET_AUDIO          (1u * 1024u * 1024u)
#define HK_BUDGET_STACKS         (1u * 1024u * 1024u)
#define HK_BUDGET_SDK_DMA        (2u * 1024u * 1024u)
#define HK_BUDGET_RESERVED_TOTAL (HK_BUDGET_CODE_STATIC + HK_BUDGET_GAME_STATE + \
    HK_BUDGET_ACTIVE_ROOM + HK_BUDGET_DECODE_SCRATCH + HK_BUDGET_STREAM_CACHE + \
    HK_BUDGET_AUDIO + HK_BUDGET_STACKS + HK_BUDGET_SDK_DMA)
#define HK_BUDGET_FREE_FLOOR     (HK_EE_RAM_BYTES - HK_BUDGET_RESERVED_TOTAL)

/* C99-compatible compile-time guard: fails if reservations exceed 32 MiB. */
typedef char hk_ee_ram_budget_must_fit[
    (HK_BUDGET_RESERVED_TOTAL <= HK_EE_RAM_BYTES) ? 1 : -1];

#endif
