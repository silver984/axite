/******************************************************************************************************************************************
 * @b CCObject.h Axite generated header.
 *
 * @brief Reconstructed cocos2d::CCObject layout based from reverse engineered binary (libcocos2d.dll). Found something wrong?
 * (https://github.com/silver984/axite)
 *
 * @note Time of generation (YY/MM/DD HH:MM:SS)
 * @version Based on Geometry Dash 2.2091
 ******************************************************************************************************************************************/

#pragma once

#include <axite/export.h>
#include <axite/libcocos2d/CCCopying.h>
#include <axite/libcocos2d/CCObjectType.h>

struct DS_Dictionary;

namespace cocos2d {

struct CCDataVisitor;

struct AXITE_EXPORT CCObject : CCCopying {
  /**
   * @public
   */
  CCObject();

  /**
   * @public
   */
  virtual ~CCObject();

  /**
   * @public
   * @b Unhookable No calls to this function
   */
  virtual void acceptVisitor(CCDataVisitor& visitor);

  /**
   * @public
   * @b Hookable
   */
  CCObject* autorelease();

  /**
   * @public
   * @author RobTop
   * @b Unhookable ICF'd
   */
  virtual bool canEncode();

  /**
   * @public
   * @b Hookable
   */
  CCObject* copy();

  /**
   * @public
   * @author RobTop
   * @b Unhookable ICF'd
   */
  static CCObject* createWithCoder(DS_Dictionary* p1);

  /**
   * @public
   * @author RobTop
   * @b Unhookable ICF'd
   */
  virtual void encodeWithCoder(DS_Dictionary* p1);

  /**
   * @public
   * @author RobTop
   * @b Unhookable No calls to this function
   */
  virtual int getTag() const;

  /**
   * @public
   * @b Unhookable No calls to this function
   */
  virtual bool isEqual(CCObject const* pObject);

  /**
   * @public
   * @b Unhookable No calls to this function
   */
  bool isSingleReference() const;

  /**
   * @public
   * @b Hookable
   */
  void release();

  /**
   * @public
   * @b Hookable
   */
  void retain();

  /**
   * @public
   * @b Hookable
   */
  unsigned int retainCount() const;

  /**
   * @public
   * @author RobTop
   * @b Unhookable No calls to this function
   */
  void setObjType(CCObjectType eObjType);

  /**
   * @public
   * @author RobTop
   * @b Unhookable No calls to this function
   */
  virtual void setTag(int nTag);

  /**
   * @public
   * @b Unhookable ICF'd
   */
  virtual void update(float dt);

  unsigned int m_uID;

  /**
   * @note default 0
   */
  int m_nLuaID;

  /**
   * @author RobTop
   * @note default -1
   */
  int m_nTag;

  /**
   * @note default 1
   */
  unsigned int m_uReference;

  /**
   * @note default 0
   */
  unsigned int m_uAutoReleaseCount;

  /**
   * @author RobTop
   */
  CCObjectType m_eObjType;

  /**
   * @author RobTop
   * @note default -1
   */
  int unk0x20;

  /**
   * @author RobTop
   * @note default -1
   */
  int unk0x24;

  /**
   * @author RobTop
   * @note default 0
   */
  int unk0x28;

  /**
   * @author RobTop
   * @note default 0
   */
  int unk0x2c;

  /**
   * @author RobTop
   * @note default 0
   */
  int unk0x30;

  /**
   * @author RobTop
   * @note default 0
   */
  int unk0x34;
};

} // namespace cocos2d