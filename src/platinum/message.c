#include "platinum/message.h"

#include "nitro/nitro.h"

#include "platinum/heap.h"
#include "platinum/narc.h"
#include "platinum/enums/pokemon_types.h"
#include "platinum/string_gf.h"
#include "platinum/enums/charcode.h"
#include "platinum/enums/text_banks.h"
#include "text/bank/poketch_link_searcher.h"
#include "text/bank/poketch_move_tester.h"


static const charcode_t sLinkSearcherText_Title[] = {
    CHAR_L, CHAR_I, CHAR_N, CHAR_K, CHAR_SPACE,
    CHAR_S, CHAR_E, CHAR_A, CHAR_R, CHAR_C, CHAR_H, CHAR_E, CHAR_R,
    CHAR_EOS
};

static const charcode_t sLinkSearcherText_TouchToBegin[] = {
    CHAR_T, CHAR_o, CHAR_u, CHAR_c, CHAR_h, CHAR_SPACE,
    CHAR_t, CHAR_o, CHAR_SPACE,
    CHAR_b, CHAR_e, CHAR_g, CHAR_i, CHAR_n, CHAR_SPACE,
    CHAR_c, CHAR_o, CHAR_m, CHAR_m, CHAR_u, CHAR_n, CHAR_i, CHAR_c, CHAR_a, CHAR_t, CHAR_i, CHAR_o, CHAR_n,
    CHAR_EXCLAMATION, CHAR_EOS
};

static const charcode_t sLinkSearcherText_Searching[] = {
    CHAR_S, CHAR_e, CHAR_a, CHAR_r, CHAR_c, CHAR_h, CHAR_i, CHAR_n, CHAR_g, CHAR_SPACE,
    CHAR_f, CHAR_o, CHAR_r, CHAR_SPACE,
    CHAR_w, CHAR_i, CHAR_r, CHAR_e, CHAR_l, CHAR_e, CHAR_s, CHAR_s, CHAR_CR,
    CHAR_c, CHAR_o, CHAR_m, CHAR_m, CHAR_u, CHAR_n, CHAR_i, CHAR_c, CHAR_a, CHAR_t, CHAR_i, CHAR_o, CHAR_n, CHAR_s, CHAR_SPACE,
    CHAR_a, CHAR_c, CHAR_t, CHAR_i, CHAR_v, CHAR_i, CHAR_t, CHAR_y, CHAR_CR,
    CHAR_P, CHAR_l, CHAR_e, CHAR_a, CHAR_s, CHAR_e, CHAR_SPACE,
    CHAR_w, CHAR_a, CHAR_i, CHAR_t, CHAR_PERIOD, CHAR_EOS
};

static const charcode_t sLinkSearcherText_Error[] = {
    CHAR_E, CHAR_r, CHAR_r, CHAR_o, CHAR_r, CHAR_EXCLAMATION, CHAR_EOS
};

static const charcode_t sLinkSearcherText_Unusable[] = {
    CHAR_S, CHAR_e, CHAR_a, CHAR_r, CHAR_c, CHAR_h, CHAR_SPACE,
    CHAR_i, CHAR_s, CHAR_SPACE,
    CHAR_u, CHAR_n, CHAR_u, CHAR_s, CHAR_a, CHAR_b, CHAR_l, CHAR_e, CHAR_SPACE,
    CHAR_h, CHAR_e, CHAR_r, CHAR_e, CHAR_PERIOD, CHAR_EOS
};

static const charcode_t sLinkSearcherText_DontMove[] = {
    CHAR_P, CHAR_l, CHAR_e, CHAR_a, CHAR_s, CHAR_e, CHAR_SPACE,
    CHAR_d, CHAR_o, CHAR_n, CHAR_SINGLE_QUOTE_CLOSE, CHAR_t, CHAR_SPACE,
    CHAR_m, CHAR_o, CHAR_v, CHAR_e, CHAR_CR,
    CHAR_w, CHAR_h, CHAR_i, CHAR_l, CHAR_e, CHAR_SPACE,
    CHAR_s, CHAR_e, CHAR_a, CHAR_r, CHAR_c, CHAR_h, CHAR_i, CHAR_n, CHAR_g, CHAR_PERIOD, CHAR_EOS
};

static const charcode_t sLinkSearcherText_Status[] = {
    CHAR_L, CHAR_I, CHAR_N, CHAR_K, CHAR_SPACE,
    CHAR_S, CHAR_T, CHAR_A, CHAR_T, CHAR_U, CHAR_S, CHAR_EOS
};

static const charcode_t sLinkSearcherText_UnionRoom[] = {
    CHAR_U, CHAR_n, CHAR_i, CHAR_o, CHAR_n, CHAR_SPACE,
    CHAR_R, CHAR_o, CHAR_o, CHAR_m, CHAR_EOS
};

static const charcode_t sLinkSearcherText_Underground[] = {
    CHAR_U, CHAR_n, CHAR_d, CHAR_e, CHAR_r, CHAR_g, CHAR_r, CHAR_o, CHAR_u, CHAR_n, CHAR_d, CHAR_EOS
};

static const charcode_t sLinkSearcherText_Colosseum[] = {
    CHAR_C, CHAR_o, CHAR_l, CHAR_o, CHAR_s, CHAR_s, CHAR_e, CHAR_u, CHAR_m, CHAR_EOS
};

static const charcode_t sLinkSearcherText_OtherLinks[] = {
    CHAR_O, CHAR_t, CHAR_h, CHAR_e, CHAR_r, CHAR_SPACE,
    CHAR_L, CHAR_i, CHAR_n, CHAR_k, CHAR_s, CHAR_EOS
};

static const charcode_t *const sLinkSearcherTexts[] = {
    [LinkSearcher_Text_Title] = sLinkSearcherText_Title,
    [LinkSearcher_Text_TouchToBegin] = sLinkSearcherText_TouchToBegin,
    [LinkSearcher_Text_Searching] = sLinkSearcherText_Searching,
    [LinkSearcher_Text_Error] = sLinkSearcherText_Error,
    [LinkSearcher_Text_Unusable] = sLinkSearcherText_Unusable,
    [LinkSearcher_Text_DontMove] = sLinkSearcherText_DontMove,
    [LinkSearcher_Text_Status] = sLinkSearcherText_Status,
    [LinkSearcher_Text_UnionRoom] = sLinkSearcherText_UnionRoom,
    [LinkSearcher_Text_Underground] = sLinkSearcherText_Underground,
    [LinkSearcher_Text_Colosseum] = sLinkSearcherText_Colosseum,
    [LinkSearcher_Text_OtherLinks] = sLinkSearcherText_OtherLinks,
};


static const charcode_t sPokemonType_Normal[] = {CHAR_N, CHAR_O, CHAR_R, CHAR_M, CHAR_A, CHAR_L, CHAR_EOS};
static const charcode_t sPokemonType_Fighting[] = {CHAR_F, CHAR_I, CHAR_G, CHAR_H, CHAR_T, CHAR_I, CHAR_N, CHAR_G, CHAR_EOS};
static const charcode_t sPokemonType_Flying[] = {CHAR_F, CHAR_L, CHAR_Y, CHAR_I, CHAR_N, CHAR_G, CHAR_EOS};
static const charcode_t sPokemonType_Poison[] = {CHAR_P, CHAR_O, CHAR_I, CHAR_S, CHAR_O, CHAR_N, CHAR_EOS};
static const charcode_t sPokemonType_Ground[] = {CHAR_G, CHAR_R, CHAR_O, CHAR_U, CHAR_N, CHAR_D, CHAR_EOS};
static const charcode_t sPokemonType_Rock[] = {CHAR_R, CHAR_O, CHAR_C, CHAR_K, CHAR_EOS};
static const charcode_t sPokemonType_Bug[] = {CHAR_B, CHAR_U, CHAR_G, CHAR_EOS};
static const charcode_t sPokemonType_Ghost[] = {CHAR_G, CHAR_H, CHAR_O, CHAR_S, CHAR_T, CHAR_EOS};
static const charcode_t sPokemonType_Steel[] = {CHAR_S, CHAR_T, CHAR_E, CHAR_E, CHAR_L, CHAR_EOS};
static const charcode_t sPokemonType_Unknown[] = {CHAR_QUESTION, CHAR_QUESTION, CHAR_QUESTION, CHAR_EOS};
static const charcode_t sPokemonType_Fire[] = {CHAR_F, CHAR_I, CHAR_R, CHAR_E, CHAR_EOS};
static const charcode_t sPokemonType_Water[] = {CHAR_W, CHAR_A, CHAR_T, CHAR_E, CHAR_R, CHAR_EOS};
static const charcode_t sPokemonType_Grass[] = {CHAR_G, CHAR_R, CHAR_A, CHAR_S, CHAR_S, CHAR_EOS};
static const charcode_t sPokemonType_Electric[] = {CHAR_E, CHAR_L, CHAR_E, CHAR_C, CHAR_T, CHAR_R, CHAR_I, CHAR_C, CHAR_EOS};
static const charcode_t sPokemonType_Psychic[] = {CHAR_P, CHAR_S, CHAR_Y, CHAR_C, CHAR_H, CHAR_I, CHAR_C, CHAR_EOS};
static const charcode_t sPokemonType_Ice[] = {CHAR_I, CHAR_C, CHAR_E, CHAR_EOS};
static const charcode_t sPokemonType_Dragon[] = {CHAR_D, CHAR_R, CHAR_A, CHAR_G, CHAR_O, CHAR_N, CHAR_EOS};
static const charcode_t sPokemonType_Dark[] = {CHAR_D, CHAR_A, CHAR_R, CHAR_K, CHAR_EOS};

static const charcode_t *const sPokemonTypeNames[NUM_POKEMON_TYPES] = {
    [TYPE_NORMAL] = sPokemonType_Normal,
    [TYPE_FIGHTING] = sPokemonType_Fighting,
    [TYPE_FLYING] = sPokemonType_Flying,
    [TYPE_POISON] = sPokemonType_Poison,
    [TYPE_GROUND] = sPokemonType_Ground,
    [TYPE_ROCK] = sPokemonType_Rock,
    [TYPE_BUG] = sPokemonType_Bug,
    [TYPE_GHOST] = sPokemonType_Ghost,
    [TYPE_STEEL] = sPokemonType_Steel,
    [TYPE_MYSTERY] = sPokemonType_Unknown,
    [TYPE_FIRE] = sPokemonType_Fire,
    [TYPE_WATER] = sPokemonType_Water,
    [TYPE_GRASS] = sPokemonType_Grass,
    [TYPE_ELECTRIC] = sPokemonType_Electric,
    [TYPE_PSYCHIC] = sPokemonType_Psychic,
    [TYPE_ICE] = sPokemonType_Ice,
    [TYPE_DRAGON] = sPokemonType_Dragon,
    [TYPE_DARK] = sPokemonType_Dark,
};


static const charcode_t sMoveTesterText_NotEffective[] = {
    CHAR_N, CHAR_o, CHAR_t, CHAR_SPACE,
    CHAR_e, CHAR_f, CHAR_f, CHAR_e, CHAR_c, CHAR_t, CHAR_i, CHAR_v, CHAR_e,
    CHAR_EOS
};

static const charcode_t sMoveTesterText_NotVeryEffective[] = {
    CHAR_N, CHAR_o, CHAR_t, CHAR_SPACE,
    CHAR_v, CHAR_e, CHAR_r, CHAR_y, CHAR_SPACE,
    CHAR_e, CHAR_f, CHAR_f, CHAR_e, CHAR_c, CHAR_t, CHAR_i, CHAR_v, CHAR_e,
    CHAR_EOS
};

static const charcode_t sMoveTesterText_RegularlyEffective[] = {
    CHAR_R, CHAR_e, CHAR_g, CHAR_u, CHAR_l, CHAR_a, CHAR_r, CHAR_l, CHAR_y, CHAR_SPACE,
    CHAR_e, CHAR_f, CHAR_f, CHAR_e, CHAR_c, CHAR_t, CHAR_i, CHAR_v, CHAR_e,
    CHAR_EOS
};

static const charcode_t sMoveTesterText_SuperEffective[] = {
    CHAR_S, CHAR_u, CHAR_p, CHAR_e, CHAR_r, CHAR_SPACE,
    CHAR_e, CHAR_f, CHAR_f, CHAR_e, CHAR_c, CHAR_t, CHAR_i, CHAR_v, CHAR_e,
    CHAR_EOS
};

static const charcode_t sMoveTesterText_None[] = {
    CHAR_N, CHAR_o, CHAR_n, CHAR_e,
    CHAR_EOS
};

static const charcode_t *const sMoveTesterTexts[TEXT_BANK_POKETCH_MOVE_TESTER_ENTRY_COUNT] = {
    [MoveTester_Text_NotEffective] = sMoveTesterText_NotEffective,
    [MoveTester_Text_NotVeryEffective] = sMoveTesterText_NotVeryEffective,
    [MoveTester_Text_NotVeryEffective2] = sMoveTesterText_NotVeryEffective,
    [MoveTester_Text_RegularlyEffective] = sMoveTesterText_RegularlyEffective,
    [MoveTester_Text_SuperEffective] = sMoveTesterText_SuperEffective,
    [MoveTester_Text_SuperEffective2] = sMoveTesterText_SuperEffective,
    [MoveTester_Text_None] = sMoveTesterText_None,
};


const charcode_t sObtainedPokemonText[] = {
    CHAR_O, CHAR_B, CHAR_T, CHAR_A, CHAR_I, CHAR_N, CHAR_E, CHAR_D, CHAR_SPACE, CHAR_P, CHAR_O, CHAR_K, CHAR_e_ACUTE, CHAR_M, CHAR_O, CHAR_N, CHAR_EOS
};

const charcode_t sBerriesText[] = {CHAR_B, CHAR_E, CHAR_R, CHAR_R, CHAR_I, CHAR_E, CHAR_S, CHAR_EOS};


String *MessageBank_GetNewStringFromNARC(enum NarcID narcID, uint32_t bankID, uint32_t entryID) {
    String *string;

    if (narcID == NARC_INDEX_MSGDATA__PL_MSG && bankID == TEXT_BANK_POKETCH_BERRY_SEARCHER && entryID == 0) {
        const uint32_t length = sizeof(sBerriesText) / sizeof(charcode_t);
        string = String_Init(length);
        String_CopyNumChars(string, sBerriesText, length);
    } else if (narcID == NARC_INDEX_MSGDATA__PL_MSG && bankID == TEXT_BANK_POKETCH_POKEMON_HISTORY && entryID == 0) {
        const uint32_t length = sizeof(sObtainedPokemonText) / sizeof(charcode_t);
        string = String_Init(length);
        String_CopyNumChars(string, sObtainedPokemonText, length);
    } else {
        GF_ASSERT(false);
        string = nullptr;
    }
    return string;
}

MessageLoader *MessageLoader_Init(enum NarcID narcID, uint32_t bankID) {
    MessageLoader *loader = Heap_Alloc(sizeof(MessageLoader));

    if (loader) {
        loader->narcID = narcID;
        loader->bankID = bankID;
    }

    return loader;
}

void MessageLoader_Free(MessageLoader *loader) {
    if (loader) {
        Heap_Free(loader);
    }
}

static void MessageLoader_CopyString(String *dst, const charcode_t *src) {
    uint32_t length = 0;
    while (src[length] != CHAR_EOS) {
        length++;
    }
    String_CopyNumChars(dst, src, length + 1);
}

void MessageLoader_GetString(const MessageLoader *loader, uint32_t entryID, String *string) {
    if (loader->narcID == NARC_INDEX_MSGDATA__PL_MSG && loader->bankID == TEXT_BANK_POKEMON_TYPE_NAMES) {
        MessageLoader_CopyString(string, sPokemonTypeNames[entryID]);
    } else if (loader->narcID == NARC_INDEX_MSGDATA__PL_MSG && loader->bankID == TEXT_BANK_POKETCH_MOVE_TESTER) {
        MessageLoader_CopyString(string, sMoveTesterTexts[entryID]);
    } else if (loader->narcID == NARC_INDEX_MSGDATA__PL_MSG && loader->bankID == TEXT_BANK_POKETCH_LINK_SEARCHER) {
        MessageLoader_CopyString(string, sLinkSearcherTexts[entryID]);
    } else {
        GF_ASSERT(false);
        String_Clear(string);
    }
}
