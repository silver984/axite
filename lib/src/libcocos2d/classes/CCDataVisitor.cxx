#include <whiskey/fn_wrap.h>
#include <whiskey/libcocos2d/classes/CCDataVisitor.h>

namespace {

wsky::fn_wrap<void (*)(cocos2d::CCDataVisitor*)> const cocos2d_CCDataVisitor_ctor("??0CCDataVisitor@cocos2d@@QEAA@XZ");
wsky::fn_wrap<void (*)(cocos2d::CCDataVisitor*)> const cocos2d_CCDataVisitor_dtor("??1CCDataVisitor@cocos2d@@UEAA@XZ");

} // namespace

namespace cocos2d {}