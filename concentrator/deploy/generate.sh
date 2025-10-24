#!/bin/bash

echo "🚀 Generating deployment package 🚀"

if [ ! -f /development/build/bin/concentrator ]; then
    echo "❌ Error: concentrator binary not found! Please build the project first. ❌"
    exit 1
fi

if [ ! -d binary ]; then
    rm -rf binary
    mkdir -p binary 
fi

echo "📂 Copying files 📂"

cp /development/build/bin/concentrator binary

cp -r /development/assets .

cp -r /development/tools/sensors_simulator.sh .

echo "📦 Creating deployment archive 📦"
tar -czf /development/build/concentrator.tar.gz --exclude="generate.sh" * .env

echo " The concentrator.tar.gz was created in /development/build folder ✅"

echo "🎉 Deployment package generated successfully. 🎉"