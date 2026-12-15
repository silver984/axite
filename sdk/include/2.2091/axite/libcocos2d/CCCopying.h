#pragma once

#include <axite/export.h>

namespace cocos2d {

struct CCZone;
struct CCObject;

struct AXITE_EXPORT CCCopying {
  /// @note Out of line
  virtual CCObject* copyWithZone(CCZone* pZone);
};

} // namespace cocos2d