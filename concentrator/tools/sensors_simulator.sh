#!/bin/bash

PORT=1234

TEMPERATURE_FREQUENCY=30
TEMPERATURE_COUNTER=0
TEMPERATURE_VALUE=22

BAROMETRY_FREQUENCY=60
BAROMETRY_COUNTER=0
BAROMETRY_VALUE=1013

HUMIDITY_FREQUENCY=15
HUMIDITY_COUNTER=0
HUMIDITY_VALUE=60

while [ true ]; do
    DATE=$(date '+%d/%m/%Y %H:%M:%S')
    

    if [ $TEMPERATURE_COUNTER -gt $TEMPERATURE_FREQUENCY ]; then
        # Varia entre -2 a +2 graus do valor anterior
        VARIATION=$[$RANDOM % 5 - 2]
        TEMPERATURE=$((TEMPERATURE_VALUE + VARIATION))
        # Limita entre 15 e 35 graus
        if [ $TEMPERATURE -lt 15 ]; then TEMPERATURE=15; fi
        if [ $TEMPERATURE -gt 35 ]; then TEMPERATURE=35; fi
        TEMPERATURE_VALUE=$TEMPERATURE
        
        echo "sending temperature..."
        echo "{\"type\" : \"temperature\", \"value\": ${TEMPERATURE}, \"date\":\"${DATE}\"}" | nc -4u  -w1 localhost $PORT
        TEMPERATURE_COUNTER=0

    elif [ $BAROMETRY_COUNTER -gt $BAROMETRY_FREQUENCY ]; then
        # Varia entre -10 a +10 hPa do valor anterior
        VARIATION=$[$RANDOM % 21 - 10]
        BAROMETRY=$((BAROMETRY_VALUE + VARIATION))
        # Limita entre 980 e 1050 hPa
        if [ $BAROMETRY -lt 980 ]; then BAROMETRY=980; fi
        if [ $BAROMETRY -gt 1050 ]; then BAROMETRY=1050; fi
        BAROMETRY_VALUE=$BAROMETRY
        
        echo "sending barometry..."
        echo "{\"type\" : \"barometry\", \"value\": ${BAROMETRY}, \"date\":\"${DATE}\"}" | nc -4u -w1  localhost $PORT
        BAROMETRY_COUNTER=0

    elif [ $HUMIDITY_COUNTER -gt $HUMIDITY_FREQUENCY ]; then    
        # Varia entre -5 a +5% do valor anterior
        VARIATION=$[$RANDOM % 11 - 5]
        HUMIDITY=$((HUMIDITY_VALUE + VARIATION))
        # Limita entre 30 e 95%
        if [ $HUMIDITY -lt 30 ]; then HUMIDITY=30; fi
        if [ $HUMIDITY -gt 95 ]; then HUMIDITY=95; fi
        HUMIDITY_VALUE=$HUMIDITY
        
        echo "sending humidity..."
        echo "{\"type\" : \"humidity\", \"value\": ${HUMIDITY}, \"date\":\"${DATE}\"}" | nc -4u -w1  localhost $PORT
        HUMIDITY_COUNTER=0
    else 

        TEMPERATURE_COUNTER=$((TEMPERATURE_COUNTER + 1))
        BAROMETRY_COUNTER=$((BAROMETRY_COUNTER + 1))
        HUMIDITY_COUNTER=$((HUMIDITY_COUNTER + 1))
        sleep 1
    fi
    
done