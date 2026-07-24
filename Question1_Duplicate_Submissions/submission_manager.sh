#!/bin/bash
# submission_manager.sh
# This script checks student submissions for duplicates, backs up the
# unique files, and creates a report. Any errors are stored separately.

SUBMIT_DIR="submissions"
BACKUP_DIR="backup"
REPORT_FILE="report.txt"
ERROR_FILE="errors.txt"
SEEN_FILE="seen_hashes.txt"

mkdir -p "$BACKUP_DIR"
> "$REPORT_FILE"
> "$ERROR_FILE"
> "$SEEN_FILE"

total=0
duplicates=0
backed_up=0

for file in "$SUBMIT_DIR"/*
do
    if [ -f "$file" ]
    then
        total=$((total+1))

        # generate a checksum for the file to detect duplicate content
        hash=$(md5sum "$file" | cut -d ' ' -f1)

        grep -q "$hash" "$SEEN_FILE"
        if [ $? -eq 0 ]
        then
            # hash already seen before, so this file is a duplicate
            duplicates=$((duplicates+1))
            echo "Duplicate found: $file" >> "$REPORT_FILE"
        else
            # first time seeing this hash, so back it up
            echo "$hash" >> "$SEEN_FILE"
            cp "$file" "$BACKUP_DIR" 2>> "$ERROR_FILE"
            if [ $? -eq 0 ]
            then
                backed_up=$((backed_up+1))
            fi
        fi
    else
        echo "Error: $file is not a regular file" >> "$ERROR_FILE"
    fi
done

{
echo "----- Submission Report -----"
echo "Total files processed: $total"
echo "Duplicate files found: $duplicates"
echo "Unique files backed up: $backed_up"
} >> "$REPORT_FILE"

echo "Processing complete. See $REPORT_FILE and $ERROR_FILE for details."
