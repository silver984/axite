#pragma once

#include <whiskey/export.h>

namespace cocos2d {

struct CCObject;
struct CCArray;
struct CCBool;
struct CCDictionary;
struct CCDouble;
struct CCFloat;
struct CCInteger;
struct CCSet;
struct CCString;

struct WHISKEY_EXPORT CCDataVisitor {
  virtual void visitObject(CCObject const* p) = 0;

  /// @note Out of line
  virtual void visit(CCArray const* p);

  /// @note Out of line
  virtual void visit(CCBool const* p);

  /// @note Out of line
  virtual void visit(CCDictionary const* p);

  /// @note Out of line
  virtual void visit(CCDouble const* p);

  /// @note Out of line
  virtual void visit(CCFloat const* p);

  /// @note Out of line
  virtual void visit(CCInteger const* p);

  /// @note Out of line
  virtual void visit(CCSet const* p);

  /// @note Out of line
  virtual void visit(CCString const* p);
};

} // namespace cocos2d