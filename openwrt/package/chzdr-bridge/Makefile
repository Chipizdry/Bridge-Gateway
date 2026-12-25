include $(TOPDIR)/rules.mk

PKG_NAME:=chzdr-bridge
PKG_VERSION:=0.2.1
PKG_RELEASE:=1

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

define Package/chzdr-bridge
  SECTION:=utils
  CATEGORY:=Utilities
  TITLE:=CHZDR-BRIDGE — сетевой шлюз
  DEPENDS:=+libstdcpp
endef

define Package/chzdr-bridge/description
 CHZDR-BRIDGE — служба сетевого шлюза для Banana Pi BPI-R3
 под управлением OpenWrt.
endef

define Build/Prepare
	@test -n "$(BRIDGE_GATEWAY_SOURCE_DIR)" || \
		(echo "Не задан BRIDGE_GATEWAY_SOURCE_DIR"; false)
	@test -f "$(BRIDGE_GATEWAY_SOURCE_DIR)/CMakeLists.txt" || \
		(echo "Не найден CMakeLists.txt в каталоге исходников"; false)
	@test -f "$(BRIDGE_GATEWAY_SOURCE_DIR)/src/main.cpp" || \
		(echo "Не найден src/main.cpp в каталоге исходников"; false)
	@test -f "$(BRIDGE_GATEWAY_SOURCE_DIR)/src/device_identity.cpp" || \
		(echo "Не найден модуль аппаратной идентификации"; false)
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) $(BRIDGE_GATEWAY_SOURCE_DIR)/CMakeLists.txt $(PKG_BUILD_DIR)/
	$(CP) $(BRIDGE_GATEWAY_SOURCE_DIR)/src $(PKG_BUILD_DIR)/
endef

define Package/chzdr-bridge/install
	$(INSTALL_DIR) $(1)/usr/sbin
	$(INSTALL_BIN) $(PKG_INSTALL_DIR)/usr/bin/chzdr-bridge $(1)/usr/sbin/

	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/chzdr-bridge.init $(1)/etc/init.d/chzdr-bridge
endef

$(eval $(call BuildPackage,chzdr-bridge))
