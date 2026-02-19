#!/bin/bash
logfile="$1"
linecount=$(wc -l < "$logfile")

success=$(grep -c " 2[0-9][0-9]$" "$logfile")
client=$(grep -c " 4[0-9][0-9]$" "$logfile")
server=$(grep -c " 5[0-9][0-9]$" "$logfile")

echo "Total requests: $linecount"
echo "Successful requests: $success"
echo "Client errors: $client"
echo "Server errors: $server"
echo "Top 3 endpoints:"

awk "{print $4}" "$logfile"| sort | uniq -c | sort -nr | head -3 | while read count endpoint; do
    echo "$endpoint $count"
done