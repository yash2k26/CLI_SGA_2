#!/bin/bash
# log_monitor.sh
# Watches server.log in real time and pulls out only the ERROR lines
# into a separate report file, without flooding the terminal screen.

LOG_FILE="server.log"
REPORT_FILE="error_report.log"

touch "$LOG_FILE"
> "$REPORT_FILE"

# tail -f keeps watching the file for new lines (like a live feed)
# grep filters only lines containing ERROR
# tee saves a copy into error_report.log
# > /dev/null throws away the copy that tee would normally print to
# the screen, so the terminal is not flooded with repeated output
tail -f "$LOG_FILE" | grep --line-buffered "ERROR" | tee -a "$REPORT_FILE" > /dev/null
