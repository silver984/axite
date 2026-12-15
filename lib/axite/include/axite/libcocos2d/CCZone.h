#pragma once

#include <axite/export.h>

namespace cocos2d {

struct CCObject;

struct AXITE_EXPORT CCZone {
  CCZone(CCObject* p1 = nullptr);

  CCObject* m_pCopyObject;
};

} // namespace cocos2d