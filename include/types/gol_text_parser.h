#ifndef GOL_TEXT_PARSER_H
#define GOL_TEXT_PARSER_H

#include "common.h"
#include "types/gol_file_parser.h"

// Leaf classes of GolTextParser (paperboy-n64's OtherBird, in types/gol_file_parser.h). They add
// nothing; the TUs that construct one emit its vtable and destructor locally.

// The parser GolFontTable reads text font tables with (tu_17910).
class GolFontTableTextParser : public GolTextParser {};

// The parser GolAnimationTable reads text animation files with (tu_11B40).
class GolAnimationTextParser : public GolTextParser {};

// The parser GolTextureSet reads text texture tables with (tu_29290).
class GolTextureSetParser : public GolTextParser {};

// paperboy-n64's Lorikeet: the parser CmbModelPartTrackData reads text tracks with (tu_21010).
class GolTrackTextParser : public GolTextParser {};

// paperboy-n64's Rosella: the parser GolModelMaterialTable reads text files with (tu_21F80).
class GolMaterialTextParser : public GolTextParser {};

// The parser the `.cdb` movie set (GolMovieSet, tu_10A650) reads text files with.
class GolMovieSetTextParser : public GolTextParser {};

// The parser the `.mab` resources (MaterialAnim, tu_10FA40) read text files with.
class GolMaterialAnimTextParser : public GolTextParser {};

// paperboy-n64's Corella: the parser GolModelBase reads text models with (tu_23450).
class GolModelTextParser : public GolTextParser {};

// The parser the `.emb` set ParticleEffectSet reads text files with (tu_FD0A0).
class EmbTextParser : public GolTextParser {};

#endif
