#include "../../fn_wrap.h"

#include <axite/libcocos2d/CCDataVisitor.h>
#include <axite/libcocos2d/CCObject.h>

namespace {

axite::fn_wrap<void (*)(cocos2d::CCObject*)> const cocos2d_CCObject_ctor("cocos2d::CCObject::CCObject()");
axite::fn_wrap<void (*)(cocos2d::CCObject*)> const cocos2d_CCObject_dtor("cocos2d::CCObject::~CCObject()");
axite::fn_wrap<decltype(&cocos2d::CCObject::autorelease)> const
  cocos2d_CCObject_autorelease("cocos2d::CCObject* cocos2d::CCObject::autorelease()");
axite::fn_wrap<decltype(&cocos2d::CCObject::copy)> const    cocos2d_CCObject_copy("cocos2d::CCObject* cocos2d::CCObject::copy()");
axite::fn_wrap<decltype(&cocos2d::CCObject::release)> const cocos2d_CCObject_release("void cocos2d::CCObject::release()");
axite::fn_wrap<decltype(&cocos2d::CCObject::retain)> const  cocos2d_CCObject_retain("void cocos2d::CCObject::retain()");
axite::fn_wrap<decltype(&cocos2d::CCObject::retainCount)> const
  cocos2d_CCObject_retainCount("unsigned int cocos2d::CCObject::retainCount()");

} // namespace

namespace cocos2d {

CCObject::CCObject() {
  cocos2d_CCObject_ctor(this);
}

CCObject::~CCObject() {
  cocos2d_CCObject_dtor(this);
}

void CCObject::acceptVisitor(CCDataVisitor& visitor) {
  visitor.visitObject(this);
}

CCObject* CCObject::autorelease() {
  return cocos2d_CCObject_autorelease(this);
}

bool CCObject::canEncode() {
  return false;
}

CCObject* CCObject::copy() {
  return cocos2d_CCObject_copy(this);
}

CCObject* CCObject::createWithCoder(DS_Dictionary* p1) {
  return nullptr;
}

void CCObject::encodeWithCoder(DS_Dictionary* p1) {}

int CCObject::getTag() const {
  return m_nTag;
}

bool CCObject::isEqual(CCObject const* pObject) {
  return this == pObject;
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

void CCObject::setObjType(CCObjectType eObjType) {
  m_eObjType = eObjType;
}

void CCObject::setTag(int nTag) {
  m_nTag = nTag;
}

void CCObject::update(float dt) {}

} // namespace cocos2d