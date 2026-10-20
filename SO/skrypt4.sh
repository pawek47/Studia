#!/bin/bash
#I did not use GenAI while writing this code
while read email; do
    if [[ "$email" =~ ^[a-z]+(\.[a-z]+)*@[a-z]+(\.[a-z]+)*\.[a-z]{2,}$ ]]; then
        echo "$email"
    fi
done < mails.txt
