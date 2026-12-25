#include "REL/m704dll.h"

/* The dust puffs: a ring of puffs when a player lands and a trail behind a running player.
   Both stay in place on the turning drum and fade out. Also the lane layout tables. */

const M704_DUSTCOLOR lbl_1_rodata_FE0 = { { 0x80, 0x80, 0x80, 0xFF }, { 0x40, 0x20, 0x00, 0xFF }, 0.02f };

extern M704_VTBL lbl_1_data_3EC;
extern M704_VTBL lbl_1_data_3E0;

static inline float M704_PlayerSpeedGet(M704_PLAYER *player)
{
    float speed = player->speed;
    return speed;
}

static inline ANIMDATA *M704_GameDustAnim(M704_GAME *game)
{
    return game->anim[1];
}

static inline ANIMDATA *M704_GameRunAnim(M704_GAME *game)
{
    return game->anim[0];
}

M704_OBJFC *fn_1_11734(M704_OBJFC *this, s16 no)
{
    M704_GAME *game;
    ANIMDATA *anim;

    fn_1_4F8(&this->base, 0x6C, 0, 0);
    this->base.vtbl = &lbl_1_data_3EC;
    memset(&this->anim, 0, 0x10);
    this->no = no;
    game = lbl_1_bss_0.game;
    anim = M704_GameDustAnim(game);
    this->anim = anim;
    this->mdl = Hu3DParticleCreate(this->anim, 12);
    this->particle = Hu3DData[this->mdl].hookData;
    this->particle->work = this;
    Hu3DParticleBlendModeSet(this->mdl, 0);
    Hu3DModelLayerSet(this->mdl, 4);
    Hu3DModelCameraSet(this->mdl, 1 << this->no);
    Hu3DParticleScaleSet(this->mdl, 0.0f);
    Hu3DParticleTPLvlSet(this->mdl, 0.0f);
    Hu3DParticleHookSet(this->mdl, fn_1_11F70);
    return this;
}

M704_OBJFC *fn_1_1186C(M704_OBJFC *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_3EC;
        this->particle->work = NULL;
        Hu3DModelKill(this->mdl);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

/* Puts out a ring of twelve puffs around pos. */
void fn_1_118E4(M704_OBJFC *this, HuVecF pos)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HU3D_PARTICLE_DATA *end;
    float size;

    Hu3DModelPosSetV(this->mdl, &pos);
    Hu3DParticleScaleSet(this->mdl, 0.0f);
    Hu3DParticleTPLvlSet(this->mdl, 0.0f);
    this->radius = pos.x;
    end = &this->particle->data[this->particle->maxCnt];
    i = 0;
    for (data = this->particle->data; data != end; data++, i++) {
        size = 6.0f + 6.0f * frandf();
        data->vel.x = size * sin(M_PI * (30.0f * i) / 180.0);
        data->vel.y = 2.0f;
        data->vel.z = size * cos(M_PI * (30.0f * i) / 180.0);
        size = 20.0f + 20.0f * frandf();
        data->pos.x = 20.0 * sin(M_PI * (30.0f * i) / 180.0);
        data->pos.y = 10.0f;
        data->pos.z = 20.0 * cos(M_PI * (30.0f * i) / 180.0);
        data->scale = size;
        data->speedDecay = 0.01 * (20.0f * frandf());
        data->scaleBase = size;
        data->parManId = -(frandmod(4) + 8);
        data->color.r = 0xFF;
        data->color.g = 0xFF;
        data->color.b = 0xFF;
        data->color.a = 0xFF;
    }
}

/* Keeps the puffs in place on the turning drum. */
void fn_1_11C18(M704_OBJFC *this)
{
    float angle;
    float dx;
    float dz;
    M704_PLAYER *player;
    HU3D_PARTICLE_DATA *end;
    HU3D_PARTICLE_DATA *data;

    player = lbl_1_bss_0.player[this->no];
    angle = 1.5f * M704_PlayerSpeedGet(player);
    dx = this->radius + this->radius * -cos(M_PI * angle / 180.0);
    dz = 0.3f * (this->radius * -sin(M_PI * angle / 180.0));
    end = &this->particle->data[this->particle->maxCnt];
    for (data = this->particle->data; data != end; data++) {
        if (!(data->scale <= 0.0f)) {
            data->pos.x -= dx;
            data->pos.z += dz;
        }
    }
}

void fn_1_11DBC(M704_OBJFC *this)
{
    float angle;
    float dz;
    float dx;
    M704_PLAYER *player;
    HU3D_PARTICLE_DATA *end;
    HU3D_PARTICLE_DATA *data;

    if (this->particle->dataCnt < 0) {
        return;
    }
    player = lbl_1_bss_0.player[this->no];
    angle = 1.5f * M704_PlayerSpeedGet(player);
    dx = this->radius + this->radius * -cos(M_PI * angle / 180.0);
    dz = 0.3f * (this->radius * -sin(M_PI * angle / 180.0));
    end = &this->particle->data[this->particle->maxCnt];
    for (data = this->particle->data; data != end; data++) {
        if (!(data->scale <= 0.0f)) {
            data->pos.x -= dx;
            data->pos.z += dz;
        }
    }
}

/* The puffs slow down, rise and fade out. */
void fn_1_11F70(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 num;
    s16 alpha;
    HU3D_PARTICLE_DATA *end;

    end = &particle->data[particle->maxCnt];
    particle->count == 0;
    num = 0;
    for (data = particle->data; data != end; data++) {
        if (!(data->scale <= 0.0f)) {
            data->vel.x *= 0.85f;
            data->vel.y *= 0.85f;
            data->vel.z *= 0.85f;
            VECAdd(&data->vel, &data->pos, &data->pos);
            data->vel.y += data->speedDecay;
            alpha = data->color.a + data->parManId;
            if (alpha < 1) {
                data->scale = 0.0f;
            }
            data->color.a = alpha;
            if (data->scale) {
                data->scale = data->scaleBase;
                data->scaleBase += 1.0f;
                if (data->scaleBase <= 0.01f) {
                    data->scale = 0.0f;
                }
            }
            num++;
        }
    }
    if (num == 0) {
        particle->dataCnt = -1;
    }
    else {
        particle->dataCnt = 0;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

M704_OBJF8 *fn_1_1211C(M704_OBJF8 *this, s16 no)
{
    M704_GAME *game;
    ANIMDATA *anim;

    fn_1_4F8(&this->base, 0x6C, 0, 0);
    this->base.vtbl = &lbl_1_data_3E0;
    memset(&this->anim, 0, 0x10);
    this->no = no;
    game = lbl_1_bss_0.game;
    anim = M704_GameRunAnim(game);
    this->anim = anim;
    this->mdl = Hu3DParticleCreate(this->anim, 64);
    this->particle = Hu3DData[this->mdl].hookData;
    this->particle->work = this;
    Hu3DParticleBlendModeSet(this->mdl, 1);
    Hu3DModelPosSet(this->mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(this->mdl, 4);
    Hu3DModelCameraSet(this->mdl, 1 << this->no);
    Hu3DParticleScaleSet(this->mdl, 0.0f);
    Hu3DParticleTPLvlSet(this->mdl, 0.0f);
    Hu3DParticleHookSet(this->mdl, fn_1_12750);
    return this;
}

M704_OBJF8 *fn_1_12280(M704_OBJF8 *this, s16 del)
{
    if (this) {
        this->base.vtbl = &lbl_1_data_3E0;
        this->particle->work = NULL;
        Hu3DModelKill(this->mdl);
        fn_1_5B0(&this->base, 0);
        if (del > 0) {
            fn_1_47CC(this);
        }
    }
    return this;
}

/* Puts out the next puff of the trail at pos, moving at vel. */
void fn_1_122F8(M704_OBJF8 *this, HuVecF pos, HuVecF vel)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;

    end = &this->particle->data[this->particle->maxCnt];
    data = this->particle->data;
    for (i = this->next; i > 0; i--) {
        data++;
    }
    data->pos.x = pos.x;
    data->pos.y = pos.y;
    data->pos.z = pos.z;
    data->vel.x = vel.x;
    data->vel.y = vel.y;
    data->vel.z = vel.z;
    data->scale = 30.0f + 10.0f * frandf();
    data->color.r = 0x80;
    data->color.g = 0x80;
    data->color.b = 0x80;
    data->color.a = 0xFF;
    data->speedDecay = pos.x;
    data->scaleBase = data->scale;
    this->next++;
    this->next %= this->particle->maxCnt;
}

/* Keeps the trail in place on the turning drum. */
void fn_1_12420(M704_OBJF8 *this)
{
    float angle;
    float dx;
    float dz;
    M704_PLAYER *player;
    HU3D_PARTICLE_DATA *end;
    HU3D_PARTICLE_DATA *data;

    player = lbl_1_bss_0.player[this->no];
    angle = M704_PlayerSpeedGet(player);
    end = &this->particle->data[this->particle->maxCnt];
    for (data = this->particle->data; data != end; data++) {
        if (!(data->scale <= 0.0f)) {
            dx = data->speedDecay + data->speedDecay * -cos(M_PI * angle / 180.0);
            dz = 0.3f * (data->speedDecay * -sin(M_PI * angle / 180.0));
            data->pos.x -= dx;
            data->pos.z += dz;
        }
    }
}

void fn_1_125B8(M704_OBJF8 *this)
{
    float angle;
    float dz;
    float dx;
    M704_PLAYER *player;
    HU3D_PARTICLE_DATA *end;
    HU3D_PARTICLE_DATA *data;

    player = lbl_1_bss_0.player[this->no];
    angle = M704_PlayerSpeedGet(player);
    end = &this->particle->data[this->particle->maxCnt];
    for (data = this->particle->data; data != end; data++) {
        if (!(data->scale <= 0.0f)) {
            dx = data->speedDecay + data->speedDecay * -cos(M_PI * angle / 180.0);
            dz = 0.3f * (data->speedDecay * -sin(M_PI * angle / 180.0));
            data->pos.x -= dx;
            data->pos.z += dz;
        }
    }
}

/* The trail slows, turns from grey to brown and fades out. */
void fn_1_12750(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 c;
    HU3D_PARTICLE_DATA *data2;
    HU3D_PARTICLE_DATA *end;

    end = &particle->data[particle->maxCnt];
    if (particle->count == 0) {
        for (data2 = particle->data; data2 != end; data2++) {
            data2->scale = 0.0f;
        }
    }
    for (data = particle->data; data != end; data++) {
        if (!(data->scale <= 0.0f)) {
            data->vel.x *= 0.95f;
            data->vel.y *= 0.95f;
            data->vel.z *= 0.95f;
            VECAdd(&data->vel, &data->pos, &data->pos);
            c = data->color.r + lbl_1_rodata_FE0.speed * (lbl_1_rodata_FE0.to.r - lbl_1_rodata_FE0.from.r);
            if (c < 0) {
                c = 0;
            }
            else if (c > 255) {
                c = 255;
            }
            data->color.r = c;
            c = data->color.g + lbl_1_rodata_FE0.speed * (lbl_1_rodata_FE0.to.g - lbl_1_rodata_FE0.from.g);
            if (c < 0) {
                c = 0;
            }
            else if (c > 255) {
                c = 255;
            }
            data->color.g = c;
            c = data->color.b + lbl_1_rodata_FE0.speed * (lbl_1_rodata_FE0.to.b - lbl_1_rodata_FE0.from.b);
            if (c < 0) {
                c = 0;
            }
            else if (c > 255) {
                c = 255;
            }
            data->color.b = c;
            c = data->color.a - 5.0;
            if (c < 1) {
                data->scale = 0.0f;
            }
            data->color.a = c;
            if (data->scale) {
                data->scale = data->scaleBase;
                data->scaleBase += 1.0f;
                if (data->scaleBase <= 0.01f) {
                    data->scale = 0.0f;
                }
            }
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

M704_VTBL lbl_1_data_3E0 = { NULL, NULL, { fn_1_125B8 } };
M704_VTBL lbl_1_data_3EC = { NULL, NULL, { fn_1_11DBC } };
/* The layout of each lane's lifts, walls and gaps, read by the track code. */
const M704_LANEPART lbl_1_rodata_1068[5] = {
    { 0, -60.0f, 1, 0, 0, { 0, 0, 0 } },
    { 0, -120.0f, 2, 0, 0, { 0, 0, 0 } },
    { 0, -180.0f, 2, 0, 0, { 0, 0, 0 } },
    { 0, -240.0f, 2, 0, 0, { 0, 0, 0 } },
    { 0, -300.0f, 2, 0, 0, { 0, 0, 0 } },
};
const M704_LANEPART lbl_1_rodata_10F4[6] = {
    { 1, 0.0f, 2, 0, 0, { 0, 0, 0 } },
    { 1, -60.0f, 2, 0, 0, { 0, 0, 0 } },
    { 1, -120.0f, 3, 0, 0, { 0, 0, 0 } },
    { 1, -180.0f, 2, 0, 0, { 0, 0, 0 } },
    { 1, -240.0f, 2, 0, 0, { 0, 0, 0 } },
    { 1, -300.0f, 3, 0, 0, { 0, 0, 0 } },
};
const M704_LANEPART lbl_1_rodata_119C[6] = {
    { 2, 0.0f, 2, 0, 0, { 0, 0, 0 } },
    { 2, -60.0f, 3, 0, 0, { 0, 0, 0 } },
    { 2, -120.0f, 2, 0, 0, { 0, 0, 0 } },
    { 2, -180.0f, 3, 0, 0, { 0, 0, 0 } },
    { 2, -240.0f, 2, 0, 0, { 0, 0, 0 } },
    { 2, -300.0f, 2, 0, 0, { 0, 0, 0 } },
};
const M704_LANEPART lbl_1_rodata_1244[6] = {
    { 3, 0.0f, 2, 0, 0, { 0, 0, 0 } },
    { 3, -60.0f, 2, 0, 0, { 0, 0, 0 } },
    { 3, -120.0f, 3, 0, 0, { 0, 0, 0 } },
    { 3, -180.0f, 3, 0, 1, { 0, 0, 0 } },
    { 3, -240.0f, 2, 0, 0, { 0, 0, 0 } },
    { 3, -300.0f, 3, 0, 0, { 0, 0, 0 } },
};
const M704_LANEPART lbl_1_rodata_12EC[6] = {
    { 4, 0.0f, 3, 0, 1, { 0, 0, 0 } },
    { 4, -60.0f, 2, 0, 0, { 0, 0, 0 } },
    { 4, -120.0f, 3, 0, 0, { 0, 0, 0 } },
    { 4, -180.0f, 3, 0, 1, { 0, 0, 0 } },
    { 4, -240.0f, 2, 0, 0, { 0, 0, 0 } },
    { 4, -300.0f, 2, 0, 0, { 0, 0, 0 } },
};
const M704_LANEPART lbl_1_rodata_1394[3] = {
    { 5, 0.0f, 6, 0, 0, { 0, 0, 0 } },
    { 5, -180.0f, 4, 0, 0, { 0, 0, 0 } },
    { 5, -270.0f, 3, 0, 1, { 0, 0, 0 } },
};
const M704_LANEPART lbl_1_rodata_13E8[3] = {
    { 6, 0.0f, 2, 0, 0, { 0, 0, 0 } },
    { 6, -90.0f, 4, 0, 0, { 0, 0, 0 } },
    { 6, -180.0f, 6, 0, 0, { 0, 0, 0 } },
};
const M704_LANEPART lbl_1_rodata_143C[3] = {
    { 7, 0.0f, 3, 0, 1, { 0, 0, 0 } },
    { 7, -90.0f, 6, 0, 0, { 0, 0, 0 } },
    { 7, -270.0f, 4, 0, 0, { 0, 0, 0 } },
};
