#!/usr/bin/env bash
set -eu

# udev can recreate the KVM node between two opens. Use its installed group
# for this command's lifetime and keep the job's ordinary runner UID.
if [[ -c /dev/kvm && $(stat -c %G /dev/kvm) == kvm ]]; then
  exec sudo -u "$(id -un)" -g kvm --preserve-env=NEVERD_TEST_NEVERC,NEVERD_THREADS,GITHUB_STEP_SUMMARY -- "$@"
fi
exec "$@"
