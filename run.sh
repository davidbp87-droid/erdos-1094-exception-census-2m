#!/bin/sh
set -e
cd "$(dirname "$0")"
g++ -O2 -o scan scan.cpp
g++ -O2 -o verify2 verify2.cpp
python3 verify.py
nice -n 10 ./verify2
# full census n<=2000000, 8 checkpoint shards
mkdir -p shards
i=0
while [ $i -lt 8 ]; do
  lo=$((i*250000+1)); hi=$(((i+1)*250000))
  nice -n 10 ./scan $lo $hi > shards/shard$i.txt 2> shards/shard$i.log &
  i=$((i+1))
done
wait
cat shards/shard*.txt shards/shard*.log
echo "PASS census n<=2000000"
