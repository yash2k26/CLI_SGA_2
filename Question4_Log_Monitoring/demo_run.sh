#!/bin/bash
# demo_run.sh
# Runs the full Question 4 log monitoring demo in one deterministic go,
# so nothing depends on manual timing or copy-pasting multiple lines.

cd "$(dirname "$0")"

rm -f server.log error_report.log
touch server.log
> error_report.log

tail -f server.log | grep --line-buffered "ERROR" | tee -a error_report.log > /dev/null &
TAILPID=$!

echo "INFO Server started successfully" >> server.log
sleep 1
echo "ERROR Disk write failed on /dev/sda1" >> server.log
sleep 1
echo "INFO Request handled in 120ms" >> server.log
sleep 1
echo "ERROR Database connection timeout" >> server.log
sleep 1
echo "INFO User logged in" >> server.log
sleep 1

kill "$TAILPID" 2>/dev/null

echo
echo "----- server.log -----"
cat server.log
echo
echo "----- error_report.log -----"
cat error_report.log
