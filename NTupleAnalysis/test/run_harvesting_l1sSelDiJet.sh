#!/bin/bash -e

TARGET_DIR=out2_l1sSelDiJet/sel1
[ $# -eq 0 ] || TARGET_DIR="${1}"

# Merge outputs of batch jobs into one file per sample
merge_batchOutputs.py \
  -i "${TARGET_DIR}"/jobs/*/job_*/out.root \
  -o "${TARGET_DIR}"/outputs \
  -m "^(.*)/jobs/(.*)/job_[0-9]+/out.root$" -x 2

merge_batchOutputs.py \
  -i "${TARGET_DIR}"/jobs/L1ScoutingSelection_*/job_*{0,2,4,6,8}0/out.root -p _pct005 \
  -o "${TARGET_DIR}"/outputs \
  -m "^(.*)/jobs/(.*)/job_[0-9]+/out.root$" -x 2
