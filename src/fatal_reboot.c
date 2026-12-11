/*
 * 치명적 오류(hard fault, BLE 컨트롤러 assert 등) 발생 시 시스템을 멈추지 않고 재부팅한다.
 *
 * Zephyr 기본 k_sys_fatal_error_handler 는 arch_system_halt() 로 정지하기 때문에
 * 키보드가 광고도 하지 않는 "먹통" 상태가 되어 전원을 껐다 켜야만 복구됐다.
 * 재부팅하면 1~2초 안에 다시 광고하고 호스트가 자동 재연결한다.
 * (ZMK 기반 Zephyr v4.1 에는 CONFIG_RESET_ON_FATAL_ERROR 가 없어서 직접 구현)
 */
#include <zephyr/kernel.h>
#include <zephyr/fatal.h>
#include <zephyr/sys/reboot.h>

void k_sys_fatal_error_handler(unsigned int reason, const struct arch_esf *esf) {
    ARG_UNUSED(reason);
    ARG_UNUSED(esf);

    /* &sys_reset 와 동일한 WARM 리셋: GPREGRET 에 부트로더 진입 값을 쓰지 않는다 */
    sys_reboot(SYS_REBOOT_WARM);
    CODE_UNREACHABLE;
}
