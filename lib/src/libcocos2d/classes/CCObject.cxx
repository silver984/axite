#include <whiskey/fn_wrap.h>
#include <whiskey/libcocos2d/classes/CCDataVisitor.h>
#include <whiskey/libcocos2d/classes/CCObject.h>

namespace {

wsky::fn_wrap<void (*)(cocos2d::CCObject*)> const              cocos2d_CCObject_ctor("??0CCObject@cocos2d@@QEAA@XZ");
wsky::fn_wrap<void (*)(cocos2d::CCObject*)> const              cocos2d_CCObject_dtor("??1CCObject@cocos2d@@UEAA@XZ");
wsky::fn_wrap<decltype(&cocos2d::CCObject::release)> const     cocos2d_CCObject_release("?release@CCObject@cocos2d@@QEAAXXZ");
wsky::fn_wrap<decltype(&cocos2d::CCObject::retain)> const      cocos2d_CCObject_retain("?retain@CCObject@cocos2d@@QEAAXX");
wsky::fn_wrap<decltype(&cocos2d::CCObject::retainCount)> const cocos2d_CCObject_retainCount("?retainCount@CCObject@cocos2d@@QEBAIXZ");

} // namespace

namespace cocos2d {

CCObject::CCObject() {
  cocos2d_CCObject_ctor(this);
}

CCObject::~CCObject() {
  cocos2d_CCObject_dtor(this);
}

void CCObject::acceptVisitor(CCDataVisitor& p1) {
  p1.visitObject(this);
}

bool CCObject::canEncode() {
  return false;
}

CCObject* CCObject::copy() {
  return this->copyWithZone(nullptr);
}

CCObject* CCObject::createWithCoder(DS_Dictionary* p1) {
  return nullptr;
}

void CCObject::encodeWithCoder(DS_Dictionary* p1) {}

int CCObject::getTag() const {
  return m_nTag;
}

bool CCObject::isEqual(CCObject const* p1) {
  return this == p1;
}

bool CCObject::isSingleReference() const {
  return m_uReference == 1;
}

void CCObject::release() {
  cocos2d_CCObject_release(this);
}

void CCObject::retain() {
  cocos2d_CCObject_retain(this);
}

unsigned int CCObject::retainCount() const {
  return cocos2d_CCObject_retainCount(this);
}

void CCObject::setObjType(CCObjectType p1) {
  m_eObjType = p1;
}

void CCObject::setTag(int p1) {
  m_nTag = p1;
}

void CCObject::update(float p1) {}

} // namespace cocos2d