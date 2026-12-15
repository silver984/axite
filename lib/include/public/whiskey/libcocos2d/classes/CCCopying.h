#pragma once

#include <whiskey/export.h>

namespace cocos2d {

struct CCZone;

struct WHISKEY_EXPORT CCCopying {
  /// @note Out of line
  virtual class CCObject* copyWithZone(CCZone* pZone);
};

} // namespace cocos2d