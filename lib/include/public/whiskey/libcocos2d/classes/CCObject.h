#pragma once

#include <whiskey/export.h>
#include <whiskey/libcocos2d/classes/CCCopying.h>
#include <whiskey/libcocos2d/enums/CCObjectType.h>

struct DS_Dictionary;

namespace cocos2d {

struct CCDataVisitor;

struct WHISKEY_EXPORT CCObject : CCCopying {
  CCObject();
  virtual ~CCObject();

  /// @note Out of line
  virtual void acceptVisitor(CCDataVisitor& visitor);

  /// @note Out of line
  virtual bool canEncode();

  /// @note Out of line
  virtual void encodeWithCoder(DS_Dictionary* p1);

  /// @note Out of line
  CCObject* copy();

  /// @note Out of line
  static CCObject* createWithCoder(DS_Dictionary* p1);

  /// @note Out of line
  virtual void update(float p1);

  /// @note Out of line
  virtual bool isEqual(CCObject const* p1);

  /// @note Out of line
  bool isSingleReference() const;

  /// @note Out of line
  virtual int getTag() const;

  void         release();
  void         retain();
  unsigned int retainCount() const;

  /// @note Out of line
  void setObjType(CCObjectType p1);

  /// @note Out of line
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