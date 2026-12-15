#pragma once

#include <whiskey/export.h>

namespace cocos2d {

struct WHISKEY_EXPORT CCDataVisitor {
  virtual ~CCDataVisitor();

  virtual void unk_vf_1() = 0;

  /// @note not hookable
  virtual void visit(class CCArray const* p1);

  /// @note not hookable
  virtual void visit(class CCBool const* p1);

  /// @note not hookable
  virtual void visit(class CCDictionary const* p1);

  /// @note not hookable
  virtual void visit(class CCDouble const* p1);

  /// @note not hookable
  virtual void visit(class CCFloat const* p1);

  /// @note not hookable
  virtual void visit(class CCInteger const* p1);

  /// @note not hookable
  virtual void visit(class CCSet const* p1);

  /// @note not hookable
  virtual void visit(class CCString const* p1);
};

} // namespace cocos2d