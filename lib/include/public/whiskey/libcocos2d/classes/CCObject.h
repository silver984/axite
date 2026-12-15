#pragma once

#include <whiskey/export.h>
#include <whiskey/libcocos2d/classes/CCCopying.h>
#include <whiskey/libcocos2d/enums/CCObjectType.h>

namespace cocos2d {

struct WHISKEY_EXPORT CCObject : CCCopying {
  CCObject();
  virtual ~CCObject();

  /// @note not hookable
  virtual void acceptVisitor(class CCDataVisitor* p1);

  /// @note not hookable
  virtual bool canEncode();

  /// @note not hookable
  virtual void encodeWithCoder(class DS_Dictionary* p1);

  /// @note not hookable
  CCObject* copy();

  /// @note not hookable
  static CCObject* createWithCoder(class DS_Dictionary* p1);

  /// @note not hookable
  virtual void update(float p1);

  /// @note not hookable
  virtual bool isEqual(CCObject const* p1);

  /// @note not hookable
  bool isSingleReference() const;

  /// @note not hookable
  virtual int getTag() const;

  void         release();
  void         retain();
  unsigned int retainCount() const;

  /// @note not hookable
  void setObjType(CCObjectType p1);

  /// @note not hookable
  virtual void setTag(int p1);

  unsigned int m_uID;
  int          m_nLuaID;
  int          m_nTag;
  unsigned int m_uReference;
  unsigned int m_uAutoReleaseCount;
  CCObjectType m_eObjType;
  int          unk0x20;
  int          unk0x24;
  int          unk0x28;
  int          unk0x2c;
  int          unk0x30;
  int          unk0x34;
};

} // namespace cocos2d