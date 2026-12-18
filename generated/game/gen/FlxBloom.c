/* FlxBloom.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxBloom_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef FlxBloom_gcRefs[] = {
	{(uint16_t)offsetof(FlxBloom, _listeners), 1},
	{(uint16_t)offsetof(FlxBloom, _dispatchTarget), 1},
	{(uint16_t)offsetof(FlxBloom, name), 0},
	{(uint16_t)offsetof(FlxBloom, _mask), 0},
	{(uint16_t)offsetof(FlxBloom, _maskOwner), 0},
	{(uint16_t)offsetof(FlxBloom, _parent), 0},
	{(uint16_t)offsetof(FlxBloom, loadedBy), 0},
	{(uint16_t)offsetof(FlxBloom, blendMode), 0},
	{(uint16_t)offsetof(FlxBloom, filters), 0},
	{(uint16_t)offsetof(FlxBloom, scrollRect), 0},
	{(uint16_t)offsetof(FlxBloom, opaqueBackground), 1},
	{(uint16_t)offsetof(FlxBloom, accessibilityProperties), 1},
	{(uint16_t)offsetof(FlxBloom, scale9Grid), 0},
	{(uint16_t)offsetof(FlxBloom, _clipBd), 0},
	{(uint16_t)offsetof(FlxBloom, _filterBd), 0},
	{(uint16_t)offsetof(FlxBloom, _cacheBd), 0},
	{(uint16_t)offsetof(FlxBloom, _ct), 0},
	{(uint16_t)offsetof(FlxBloom, focusRect), 1},
	{(uint16_t)offsetof(FlxBloom, contextMenu), 1},
	{(uint16_t)offsetof(FlxBloom, _children), 0},
	{(uint16_t)offsetof(FlxBloom, hitArea), 0},
	{(uint16_t)offsetof(FlxBloom, soundTransform), 1},
	{(uint16_t)offsetof(FlxBloom, _graphics), 0},
	{(uint16_t)offsetof(FlxBloom, _state), 0},
	{(uint16_t)offsetof(FlxBloom, _mouse), 0},
	{(uint16_t)offsetof(FlxBloom, _iState), 0},
	{(uint16_t)offsetof(FlxBloom, _requestedState), 0},
	{(uint16_t)offsetof(FlxBloom, _focus), 0},
	{(uint16_t)offsetof(FlxBloom, _soundTray), 0},
	{(uint16_t)offsetof(FlxBloom, _soundTrayBars), 0},
	{(uint16_t)offsetof(FlxBloom, _debugger), 0},
	{(uint16_t)offsetof(FlxBloom, _replay), 0},
	{(uint16_t)offsetof(FlxBloom, _replayCancelKeys), 0},
	{(uint16_t)offsetof(FlxBloom, _replayCallback), 1},
};
const As3Class FlxBloom_class = {
	"FlxBloom", &FlxGame_class, (void *(*)(void))FlxBloom_new,
	.gvt = &FlxBloom_gvt,
	.gcRefs = FlxBloom_gcRefs,
	.gcRefCount = 34,
};

FlxBloom *FlxBloom_new(void)
{
	if (!FlxBloom_inited)
		FlxBloom_static_init();
	FlxBloom *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxBloom_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	FlxBloom_ctor(self);
	return self;
}

void FlxBloom_ctor(FlxBloom *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 640, 480, &PlayState_class, 1, 60, 60, false));
	self->forceDebugger = true;
}

bool FlxBloom_inited;
void FlxBloom_static_init(void)
{
	if (FlxBloom_inited)
		return;
	FlxBloom_inited = true;
	FlxGame_static_init();
}
