#include <whiskey/fn_wrap.h>
#include <whiskey/libcocos2d/classes/CCCopying.h>

namespace {

wsky::fn_wrap<void (*)(cocos2d::CCCopying*)> const cocos2d_CCCopying_ctor("??0CCCopying@cocos2d@@QEAA@XZ");

}

namespace cocos2d {

CCCopying::CCCopying() {
  cocos2d_CCCopying_ctor(this);
}

CCObject* CCCopying::copyWithZone(CCZone* p1) {
  return nullptr;
}

} // namespace cocos2d