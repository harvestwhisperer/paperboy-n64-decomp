#ifndef GOL_TEXT_PARSER_H
#define GOL_TEXT_PARSER_H

#include "common.h"
#include "types/gol_file_parser.h"

// Leaf classes of GolTextParser (paperboy-n64's OtherBird, in types/gol_file_parser.h). They add
// nothing; the TUs that construct one emit its vtable and destructor locally.

// The parser GolFontTable reads text font tables with (gol_font_table).
class GolFontTableTextParser : public GolTextParser {};

// The parser GolAnimationTable reads text animation files with (gol_animation_table).
class GolAnimationTextParser : public GolTextParser {};

// The parser GolTextureSet reads text texture tables with (gol_texture_set).
class GolTextureSetParser : public GolTextParser {};

// paperboy-n64's Lorikeet: the parser CmbModelPartTrackData reads text tracks with (cmb_model_part_track_data).
class GolTrackTextParser : public GolTextParser {};

// paperboy-n64's Rosella: the parser GolModelMaterialTable reads text files with (gol_model_material_table).
class GolMaterialTextParser : public GolTextParser {};

// The parser the `.cdb` movie set (GolMovieSet, movie_set) reads text files with.
class GolMovieSetTextParser : public GolTextParser {};

// The parser the `.mab` resources (MaterialAnim, material_anim) read text files with.
class GolMaterialAnimTextParser : public GolTextParser {};

// paperboy-n64's Corella: the parser GolModelBase reads text models with (gol_model_base).
class GolModelTextParser : public GolTextParser {};

// The parser the `.emb` set ParticleEffectSet reads text files with (particle_effect_set).
class EmbTextParser : public GolTextParser {};

#endif
