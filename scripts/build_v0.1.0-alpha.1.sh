#!/bin/sh
set -eu

evidence=/work/build/release-evidence
test ! -e "$evidence"
mkdir "$evidence"

run_logged() {
  log=$1
  shift
  if "$@" >"$log" 2>&1; then
    cat "$log"
  else
    status=$?
    cat "$log"
    return "$status"
  fi
}

run_logged "$evidence/configure.txt" cmake -G Ninja \
  -C /work/source/cmake/hackrf-edge-rate-transaction-diagnostic.cmake \
  -DCMAKE_TOOLCHAIN_FILE=/work/source/firmware/toolchain-arm-cortex-m.cmake \
  /work/source
run_logged "$evidence/build.txt" ninja -j6
run_logged "$evidence/test-build.txt" \
  ninja -j6 application_test baseband_test baseband_stream_input_legacy_test
run_logged "$evidence/ctest.txt" ctest --output-on-failure
run_logged "$evidence/application-test.txt" \
  /work/build/firmware/test/application/application_test
run_logged "$evidence/baseband-test.txt" \
  /work/build/firmware/test/baseband/baseband_test
run_logged "$evidence/baseband-legacy-test.txt" \
  /work/build/firmware/test/baseband/baseband_stream_input_legacy_test
run_logged "$evidence/m4-verifier-fixture.txt" \
  python3 /work/source/firmware/tools/tests/test_precision_rx_elf_verifier.py -v
run_logged "$evidence/m0-verifier-fixture.txt" \
  python3 \
  /work/source/firmware/tools/tests/test_precision_rx_application_elf_verifier.py \
  -v
run_logged "$evidence/segmented-verifier-fixture.txt" \
  python3 \
  /work/source/firmware/tools/tests/test_precision_rx_segmented_ppma_verifier.py \
  -v
run_logged "$evidence/m4-linked-verifier.txt" \
  python3 /work/source/firmware/tools/verify_precision_rx_elf.py \
  --nm /opt/build/armbin/bin/arm-none-eabi-nm \
  --objdump /opt/build/armbin/bin/arm-none-eabi-objdump \
  --json-output /work/build/precision-rx-m4-elf.json \
  /work/build/firmware/baseband/baseband_precision_rx.elf
run_logged "$evidence/m0-linked-verifier.txt" \
  python3 /work/source/firmware/tools/verify_precision_rx_application_elf.py \
  --nm /opt/build/armbin/bin/arm-none-eabi-nm \
  --objdump /opt/build/armbin/bin/arm-none-eabi-objdump \
  --json-output /work/build/precision-rx-m0-elf.json \
  /work/build/firmware/application/application.elf
run_logged "$evidence/segmented-linked-verifier.txt" \
  python3 /work/source/firmware/tools/verify_precision_rx_segmented_ppma.py \
  --elf /work/build/firmware/application/application.elf \
  --m4-elf /work/build/firmware/baseband/baseband_precision_rx.elf \
  --m4 /work/build/firmware/baseband/PRX1.bin \
  --ppma /work/build/firmware/application/precision_rx.ppma \
  --nm /opt/build/armbin/bin/arm-none-eabi-nm \
  --objdump /opt/build/armbin/bin/arm-none-eabi-objdump \
  --objcopy /opt/build/armbin/bin/arm-none-eabi-objcopy \
  --json-output /work/build/precision-rx-segmented-ppma.json
run_logged "$evidence/package-build.txt" ninja -j6 \
  firmware/portapack-mayhem-firmware.bin \
  firmware/portapack-mayhem_OCI.ppfw.tar \
  hackrf/firmware/hackrf_usb/hackrf_usb.bin \
  hackrf/firmware/hackrf_usb/hackrf_usb.dfu \
  hackrf/firmware/hackrf_usb/hackrf_usb.elf
