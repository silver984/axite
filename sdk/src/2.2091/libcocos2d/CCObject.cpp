#include "../../fnwrap.h"

#include <axite/libcocos2d/CCDataVisitor.h>
#include <axite/libcocos2d/CCObject.h>

namespace {

axite::fnwrap<void (*)(cocos2d::CCObject*)> const              cocos2dCCObjectctor("cocos2dCCObjectCCObject");
axite::fnwrap<void (*)(cocos2d::CCObject*)> const              cocos2dCCObjectdtor("cocos2dCCObject~CCObject");
axite::fnwrap<decltype(&cocos2d::CCObject::autorelease)> const cocos2dCCObjectautorelease("cocos2dCCObject*cocos2dCCObjectautorelease");
axite::fnwrap<decltype(&cocos2d::CCObject::copy)> const        cocos2dCCObjectcopy("cocos2dCCObject*cocos2dCCObjectcopy");
axite::fnwrap<decltype(&cocos2d::CCObject::release)> const     cocos2dCCObjectrelease("voidcocos2dCCObjectrelease");
axite::fnwrap<decltype(&cocos2d::CCObject::retain)> const      cocos2dCCObjectretain("voidcocos2dCCObjectretain");
axite::fnwrap<decltype(&cocos2d::CCObject::retainCount)> const cocos2dCCObjectretainCount("unsignedintcocos2dCCObjectretainCount");

} // namespace

namespace cocos2d {

CCObject::CCObject() {
  cocos2dCCObjectctor(this);
}

CCObject::~CCObject() {
  cocos2dCCObjectdtor(this);
}

void CCObject::acceptVisitor(CCDataVisitor& visitor) {
  visitor.visitObject(this);
}

CCObject* CCObject::autorelease() {
  return cocos2dCCObjectautorelease(this);
}

bool CCObject::canEncode() {
  return false;
}

CCObject* CCObject::copy() {
  return cocos2dCCObjectcopy(this);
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
  cocos2dCCObjectrelease(this);
}

void CCObject::retain() {
  cocos2dCCObjectretain(this);
}

unsigned int CCObject::retainCount() const {
  return cocos2dCCObjectretainCount(this);
}

void CCObject::setObjType(CCObjectType eObjType) {
  m_eObjType = eObjType;
}

void CCObject::setTag(int nTag) {
  m_nTag = nTag;
}

void CCObject::update(float dt) {}

} // namespace cocos2d