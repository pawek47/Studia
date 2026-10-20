#!/bin/bash
docker build -t moja-strona .
docker run -d -p 8080:80 moja-strona
echo "Otwórz: http://localhost:8080"
