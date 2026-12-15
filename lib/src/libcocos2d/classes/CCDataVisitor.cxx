#include <whiskey/libcocos2d/classes/CCDataVisitor.h>

#include <whiskey/fn_wrap.h>

namespace cocos2d {

void CCDataVisitor::visit(CCArray const* p) {
  visitObject(p);
}

void CCDataVisitor::visit(CCBool const* p) {
  visitObject(p);
}

void CCDataVisitor::visit(CCDictionary const* p) {
  visitObject(p);
}

void CCDataVisitor::visit(CCDouble const* p) {
  visitObject(p);
}

void CCDataVisitor::visit(CCFloat const* p) {
  visitObject(p);
}

void CCDataVisitor::visit(CCInteger const* p) {
  visitObject(p);
}

void CCDataVisitor::visit(CCSet const* p) {
  visitObject(p);
}

void CCDataVisitor::visit(CCString const* p) {
  visitObject(p);
}

} // namespace cocos2d