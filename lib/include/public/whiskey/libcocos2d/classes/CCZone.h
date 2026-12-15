#pragma once

#include <whiskey/export.h>

namespace cocos2d {

struct CCObject;

struct WHISKEY_EXPORT CCZone {
  CCZone(CCObject* p1 = nullptr);

  CCObject* m_pCopyObject;
};

} // namespace cocos2d