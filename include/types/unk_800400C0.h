#ifndef UNK_800400C0_H
#define UNK_800400C0_H

#include "common.h"
#include "types/gol_file_parser.h"

// Leaf classes of Unk_800400C0 (paperboy-n64's OtherBird, in types/gol_file_parser.h). They add
// nothing; the TUs that construct one emit its vtable and destructor locally.

// The parser Unk_80001498 reads text font tables with (tu_17910).
class Unk_800013E8 : public Unk_800400C0 {};

// The parser Unk_80000FA0 reads text animation files with (tu_11B40).
class Unk_80000EF0 : public Unk_800400C0 {};

// The parser Unk_800023D0 reads text texture tables with (tu_29290).
class Unk_80002320 : public Unk_800400C0 {};

// paperboy-n64's Lorikeet: the parser CmbModelPartTrackData reads text tracks with (tu_21010).
class Unk_80001910 : public Unk_800400C0 {};

// paperboy-n64's Rosella: the parser GolModelMaterialTable reads text files with (tu_21F80).
class Unk_80001A10 : public Unk_800400C0 {};

// The parser the `.cdb` movie set (Unk_80142D84, tu_10A650) reads text files with.
class Unk_8012CA50 : public Unk_800400C0 {};

// The parser the `.mab` resources (Unk_8012D0D0, tu_10FA40) read text files with.
class Unk_8012D020 : public Unk_800400C0 {};

// paperboy-n64's Corella: the parser GolModelBase reads text models with (tu_23450).
class Unk_80001BF8 : public Unk_800400C0 {};

// The parser the `.emb` set Unk_80129ED0 reads text files with (tu_FD0A0).
class Unk_80129E20 : public Unk_800400C0 {};

#endif
