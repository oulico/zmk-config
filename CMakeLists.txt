# Zephyr module (zephyr/module.yml) 소스: 펌웨어 안정성 보조 코드
if(CONFIG_REBOOT)
  zephyr_library()
  zephyr_library_sources(src/fatal_reboot.c)
endif()
