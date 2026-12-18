/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)PlayState_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, _fx), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 4,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->_bloom = 6;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

/* This is where everything gets set up for the game state */
void PlayState_create(PlayState *self)
{
	FlxText *text = NULL;
	uint32_t particles = 0;
	FlxEmitter *emitter = NULL;
	FlxParticle *particle = NULL;
	As3List *colors = NULL;
	uint32_t i = 0;
	Number _t1;
	Number _t2;
	uint32_t _t3;
	const char *_t4;
	As3List *_t5;
	int32_t _t6;
	AS3_SELF(self);
	/* Title text, nothing crazy here! */
	text = FlxText_new(((Number)FlxG_width / 4), (((Number)FlxG_height / 2) - 20), AS3_UINT(((Number)FlxG_width / 2)), "FlxBloom", true);
	FlxText_setFormat((FlxText *)text, NULL, 32, FlxG_WHITE, "center", 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)text);
	text = (_t1 = ((Number)FlxG_width / 4), _t2 = (((Number)FlxG_height / 2) + 20), _t3 = AS3_UINT(((Number)FlxG_width / 2)), _t4 = NativeText_lang("PlayState.create#3", "press space to toggle"), FlxText_new(_t1, _t2, _t3, _t4, true));
	FlxText_setFormat((FlxText *)text, NULL, 16, FlxG_BLUE, "center", 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)text);
	/* This is the sprite we're going to use to help with the light bloom effect */
	/* First, we're going to initialize it to be a fraction of the screens size */
	AS3_STORE_FIELD(FlxSprite *, self, self->_fx, FlxSprite_new(0, 0, NULL));
	FlxSprite_makeGraphic((FlxSprite *)self->_fx, AS3_UINT(((Number)FlxG_width / self->_bloom)), AS3_UINT(((Number)FlxG_height / self->_bloom)), 0, true, NULL);
	FlxSprite_setOriginToCorner((FlxSprite *)self->_fx);
	/* Zero out the origin so scaling goes from top-left, not from center */
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_fx)->scale)->x = (Number)(self->_bloom);
	/* Scale it up to be the same size as the screen again */
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_fx)->scale)->y = (Number)(self->_bloom);
	/* Scale it up to be the same size as the screen again */
	AS3_NN(FlxSprite *, self->_fx)->antialiasing = true;
	/* Set AA to true for maximum blurry */
	AS3_STORE_WB(const char *, AS3_NN(FlxSprite *, self->_fx)->blend, "screen");
	/* Set blend mode to "screen" to make the blurred copy transparent and brightening */
	/* Note that we do not add it to the game state!  It's just a helper, not a "real" sprite. */
	/* Then we scale the screen buffer down, so it draws a smaller version of itself */
	/* into our tiny FX buffer, which is already scaled up.  The net result of this operation */
	/* is a blurry image that we can render back over the screen buffer to create the bloom. */
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, AS3_NN(FlxCamera *, FlxG_camera)->screen)->scale)->x = ((Number)1 / self->_bloom);
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, AS3_NN(FlxCamera *, FlxG_camera)->screen)->scale)->y = ((Number)1 / self->_bloom);
	/* This is the particle emitter that spews things off the bottom of the screen. */
	/* I'm not going to go over it in too much detail here, but basically we */
	/* create the emitter, then we create 50 16x16 sprites and add them to it. */
	particles = 50;
	emitter = FlxEmitter_new(0, (Number)(((int64_t)FlxG_height + 8)), (Number)(particles));
	AS3_NN(FlxEmitter *, emitter)->width = (Number)(FlxG_width);
	AS3_NN(FlxEmitter *, emitter)->y = (Number)(((int64_t)FlxG_height + 20));
	AS3_NN(FlxEmitter *, emitter)->gravity = (-40);
	FlxEmitter_setXSpeed((FlxEmitter *)emitter, (-20), 20);
	FlxEmitter_setYSpeed((FlxEmitter *)emitter, (-75), (-25));
	colors = LIST(any_num(FlxG_BLUE), any_num((((int32_t)(FlxG_BLUE) | (int32_t)(FlxG_GREEN)))), any_num(FlxG_GREEN), any_num((((int32_t)(FlxG_GREEN) | (int32_t)(FlxG_RED)))), any_num(FlxG_RED));
	for (i = 0; i < particles; i++) {
		particle = FlxParticle_new();
		FlxSprite_makeGraphic((FlxSprite *)particle, 32, 32, AS3_UINT(any_to_num((_t5 = colors, _t6 = AS3_INT((FlxG_random() * List_length(AS3_NN(As3List *, colors)))), List_get(_t5, _t6)))), false, NULL);
		AS3_NN(FlxParticle *, particle)->exists = false;
		FlxGroup_add((FlxGroup *)emitter, (FlxBasic *)particle);
	}
	FlxEmitter_start((FlxEmitter *)emitter, false, 0, 0.1, 0);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)emitter);
	/* Allows users to toggle the effect on and off with the space bar. Effect starts on. */
	self->toggle = true;
}

void PlayState_update(PlayState *self)
{
	AS3_SELF(self);
	if (Input_justPressed((Input *)FlxG_keys, "SPACE")) {
		self->toggle = !self->toggle;
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
}

/* This is where we do the actual drawing logic for the game state */
void PlayState_draw(PlayState *self)
{
	AS3_SELF(self);
	/* This draws all the game objects */
	SUPER(FlxGroup_draw((FlxGroup *)self));
	if (self->toggle) {
		/* The actual blur process is quite simple now. */
		/* First we draw the contents of the screen onto the tiny FX buffer: */
		FlxSprite_stamp((FlxSprite *)self->_fx, AS3_NN(FlxCamera *, FlxG_camera)->screen, 0, 0);
		/* Then we draw the scaled-up contents of the FX buffer back onto the screen: */
		V_FlxBasic_draw(self->_fx);
	}
}

void PlayState_static_init(void)
{
}
