#!/bin/bash -e

[ $# -gt 0 ] || exit 1

EXE=merge_batchOutputs.py
#EXE="echo ${EXE}"

for targetDir in $@; do

  # Merge outputs of batch jobs into one file per sample
  ${EXE} \
    -i "${targetDir}/jobs/*/job_*/out.root" \
    -o "${targetDir}"/outputs \
    -m "^(.*)/jobs/(.*)/job_[0-9]+/out.root$" -x 2

  # Harvest 5% of L1ScoutingSelection data in a separate file
  ${EXE} \
    -i "${targetDir}/jobs/L1ScoutingSelection_*/job_*"{0,2,4,6,8}0/out.root -p _pct005 \
    -o "${targetDir}"/outputs \
    -m "^(.*)/jobs/(.*)/job_[0-9]+/out.root$" -x 2

  # Harvest outputs for trigger-efficiency measurement
  ${EXE} \
    -i "${targetDir}/trigEff/jobs/*/job_*/out.root" \
    -o "${targetDir}"/trigEff/outputs \
    -m "^(.*)/jobs/(.*)/job_[0-9]+/out.root$" -x 2
done
