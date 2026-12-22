#include "common.h"
#include "types/particle_system.h"
#include "types/particle_effect.h"
#include "types/game_object.h"
#include "types/particle_effect_record.h"
#include "types/effect_resources.h"
#include "types/n64_material_set.h"
#include "types/track_obj.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/effect_resources.h"
#include "src/seg2/particle_system.h"
#include "types/chase_camera.h"
#include "types/text_renderer.h"
#include "src/main/name_utils.h"
#include "src/main/math.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/text_renderer.h"

static inline ParticleSystem* systemOf(TrackObj* handle) {
    return handle->particles;
}

static inline void addOffset(Vec3f* v, Vec3f* o) {
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_addTo(Vec3f* v, Vec3f* d) {
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

// -256..255 from the shared random table (name_utils).
static inline s32 randomSpread() {
    gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
    return (gRandTable[gRandIndex] & 0x1FF) - 0x100;
}

void ParticleEffect::setWidth(f32 v) {
    this->width = v;
}

void ParticleEffect::setHeight(f32 v) {
    this->height = v;
}

f32 ParticleEffect::getWidth() {
    return this->width;
}

f32 ParticleEffect::getHeight() {
    return this->height;
}

void ParticleEffect::enable() {
    enabled = 1;
}

void ParticleEffect::disable() {
    enabled = 0;
}

ParticleEffect::ParticleEffect() {
    elapsed = 0;
    enabled = 0;
}

ParticleEffect::~ParticleEffect() {
}

void ParticleEffect::setup(s32 type, GameObject* owner, EffectRecord* record) {
    ParticleEffectRecord* rec = (ParticleEffectRecord*)record;

    this->width = rec->width;
    widthGrowth = rec->widthGrowth;
    this->height = rec->height;
    heightGrowth = rec->heightGrowth;
    radius = rec->radius;
    unk34 = rec->unk3C;
    accel = rec->accel;
    steer = rec->steer;
    steerMaxSpeed = rec->steerMaxSpeed;
    steerStrength = rec->steerStrength;
    offset = rec->offset;
    Effect::setup(type, owner, record);
}

void ParticleEffect::release() {
    Effect::release();
}

s32 ParticleEffect::draw() {
    Effect::draw();
    if (active != 0 && obj != 0) {
        systemOf(obj)->draw(gGameContextPtr->app->renderDevice);
    }
    return 0;
}

void ParticleEffect::activate() {
    Effect::activate();
}

void ParticleEffect::deactivate() {
    Effect::deactivate();
}

void ParticleEffect::takeResource(TrackObj* handle) {
    N64MaterialSet* materials;

    Effect::takeResource(handle);
    materials = record->materials;
    GolMaterial* m = materials->getMaterial(0);
    ParticleSystem* system = handle->particles;
    system->setShapeAndMaterial(m, this->width, this->height, widthGrowth, heightGrowth, radius, (Vec3f*)&accel);
}

void ParticleEffect::releaseResource() {
    Effect::releaseResource();
}

s32 ParticleEffect::update(s32 dt) {
    if (next != NULL) {
        next->update(dt);
    }
    if (active != 0) {
        TrackObj* handle = obj;
        if (handle != NULL) {
            if (enabled != 0) {
                u32 period = ((ParticleEffectRecord*)record)->emitPeriod;
                if (period != 0) {
                    for (elapsed += dt; period < elapsed; elapsed -= period) {
                        emit(NULL, NULL, -1);
                    }
                } else {
                    elapsed = 0;
                }
            }
            systemOf(obj)->update(dt);
            if (steer != 0) {
                Vec3f pos;
                owner->getPosition(&pos);
                addOffset(&pos, &offset);
                systemOf(obj)->steerTowards(dt, steerMaxSpeed, steerStrength, &pos);
            }
        } else {
            takeResource(gEffectResources->lists[2].claimAny(this));
        }
    }
    return 0;
}

// Writes `str` in particles, one per character, centred on the owner and running along the
// camera's right-hand side (`arg` is the object to emit from; NULL: the owner).
void ParticleEffect::emitText(const char* str, GameObject* arg) {
    ChaseCamera* cam = gChaseCamera;
    Vec3f fwd;
    Vec3f up;
    Vec3f side;
    Vec3f pos;
    Vec3f step;
    f32 half;
    f32 width;

    if (cam == NULL) {
        return;
    }
    half = (s32)(strlen(str) >> 1);
    width = this->width;
    cam->getOrientation(&fwd, &up);
    vec3_cross(&side, &fwd, &up);
    vec3_normalize(&side, &side);
    vec3_scaleTo(&step, &side, width * half);
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    vec3_addTo(&pos, &step);
    while (*str != '\0') {
        s32 ch = *str;

        emit(arg, &pos, ch);
        gTextRenderer->scale = 1.0f;
        vec3_scaleTo(&step, &side, gTextRenderer->getAdvance(ch) * -width);
        str++;
        vec3_addTo(&pos, &step);
    }
}

// Emits the record's count of particles from `arg` (an object; NULL: the owner): at its
// position plus the record's offset (in its frame) and `pos` if given, moving with the record's
// velocity (in its frame) spread at random. A character other than -1 sets the particle's
// material to the text renderer's glyph; a space emits nothing.
void ParticleEffect::emit(GameObject* arg, Vec3f* pos, s32 ch) {
    GameObject* src = arg;
    ParticleEffectRecord* rec;
    s32 n;

    if (src == NULL) {
        src = owner;
    }
    rec = (ParticleEffectRecord*)record;
    n = rec->count;
    if (active == 0 || obj == NULL) {
        return;
    }
    while (1) {
        s32 left = n--;
        if (left == 0) {
            break;
        }
        Vec3f off;
        Vec3f at;
        Vec3f fwd;
        Vec3f up;
        Vec3f side;
        Vec3f v;
        Vec3f vel;
        Vec3f tmp;
        Particle* p;

        src->getOrientation(&fwd, &up);
        vec3_cross(&side, &fwd, &up);
        *(Vec3f*)&v = rec->velocity;
        v.x += randomSpread() * rec->spread.x;
        v.y += randomSpread() * rec->spread.y;
        v.z += randomSpread() * rec->spread.z;
        vel.z = 0.0f;
        vel.y = 0.0f;
        vel.x = 0.0f;
        vec3_scaleTo(&tmp, &fwd, v.x);
        vec3_addTo(&vel, &tmp);
        vec3_scaleTo(&tmp, &side, v.y);
        vec3_addTo(&vel, &tmp);
        vec3_scaleTo(&tmp, &up, v.z);
        vec3_addTo(&vel, &tmp);
        src->getPosition(&at);
        off = rec->offset;
        vec3_scaleTo(&tmp, &fwd, off.x);
        vec3_addTo(&at, &tmp);
        vec3_scaleTo(&tmp, &side, off.y);
        vec3_addTo(&at, &tmp);
        vec3_scaleTo(&tmp, &up, off.z);
        vec3_addTo(&at, &tmp);
        if (pos != NULL) {
            vec3_addTo(&at, pos);
        }
        systemOf(obj)->width = this->width * 32.0f;
        systemOf(obj)->height = this->height * 32.0f;
        if (ch != ' ') {
            p = systemOf(obj)->spawn(&at, &vel, 1000);
            if (ch != -1) {
                // the glyph image's first material
                p->material = gTextRenderer->getGlyphImage(ch)->entries[0];
            }
        }
    }
}
