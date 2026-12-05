/* FlxBloom: the lower screen and the 3D depth of the hand port (game/port.c).
   ADAPTATION: Flash has no second screen and no stereo picture; the left eye is the original frame, without what the
   lower screen shows. */
#include "platform/flash/port_hooks.h"

/* The squares rise in three layers: behind, on and in front of the screen.
   Which of the three is fixed for a particle: its place in its emitter. */
static float particle_layer(void *particle)
{
	static const float layers[] = {0.7f, 0.0f, -0.7f};
	PlayState *s = PORT_STATE(PlayState);
	for (int32_t i = 0; s != NULL && i < (int32_t)s->members->length; i++) {
		FlxBasic *e = List_getObj(s->members, i);
		if (e == NULL || !as3_is(e, &FlxEmitter_class)) {
			continue;
		}
		As3List *m = ((FlxEmitter *)e)->members;
		static int32_t last; /* drawn in their order: the next one is the one after it */
		for (uint32_t k = 0; k < m->length; k++) {
			int32_t at = (int32_t)((last + 1 + k) % m->length);
			if (List_getObj(m, at) == particle) {
				last = at;
				return layers[at % 3];
			}
		}
	}
	return 0;
}

/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	if (as3_is(object, &FlxParticle_class)) {
		*depth = particle_layer(object);
	} else if (as3_is(object, &FlxText_class)) { /* "press space to toggle": the lower screen says which buttons */
		const char *t = FlxText_get_text(object);
		return t == NULL || strncmp(t, "press", 5) != 0;
	}
	return true; /* the title and the helper picture stay on the screen */
}

/* is the effect on, and how it works */
/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF000000u);
	PortHooks_text(dst, 0, 10, 320, "FlxBloom", 16, 0xFFFFFFFFu, "center", NULL);
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL) {
		return true;
	}
	bool on = s->toggle;
	PortHooks_rect(dst, 30, 50, 260, 50, on ? 0xFF0090E9u : 0xFF303030u);
	PortHooks_text(dst, 30, 56, 260, on ? "BLOOM  ON" : "BLOOM  OFF", 32, 0xFFFFFFFFu, "center", NULL);
	PortHooks_text(dst, 0, 116, 320, on
		? "Each frame the screen is drawn into a tiny helper\nsprite, then that sprite is drawn back over the\nscreen 6 times bigger, smoothed, with the\n\"screen\" blend mode: bright things glow."
		: "The helper sprite is not drawn: plain picture.", 8, 0xFFB0C0D0u, "center", NULL);
	PortHooks_text(dst, 0, 190, 320, "A / B / X / Y / touch: toggle", 8, 0xFFFFFFFFu, "center", NULL);
	return true;
}
