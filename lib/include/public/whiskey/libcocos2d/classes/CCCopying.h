#pragma once

#include <whiskey/export.h>

namespace cocos2d {

struct WHISKEY_EXPORT CCCopying {
  CCCopying();

  /// @note not hookable
  virtual class CCObject* copyWithZone(class CCZone* p1);
};

} // namespace cocos2d