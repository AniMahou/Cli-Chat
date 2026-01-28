#!/bin/bash

# Verification Script for CLI Chat Network Project
# This script checks that all files are present and complete

echo "=========================================="
echo "  CLI Chat Network - File Verification"
echo "=========================================="
echo ""

# Color codes
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Counters
TOTAL=0
PRESENT=0
MISSING=0

# Function to check file
check_file() {
    local file=$1
    local min_lines=$2
    TOTAL=$((TOTAL + 1))
    
    if [ -f "$file" ]; then
        lines=$(wc -l < "$file")
        if [ "$lines" -ge "$min_lines" ]; then
            echo -e "${GREEN}✓${NC} $file ($lines lines)"
            PRESENT=$((PRESENT + 1))
        else
            echo -e "${YELLOW}⚠${NC} $file (only $lines lines, expected $min_lines+)"
            PRESENT=$((PRESENT + 1))
        fi
    else
        echo -e "${RED}✗${NC} $file - MISSING"
        MISSING=$((MISSING + 1))
    fi
}

echo "Checking Common Module..."
check_file "common/protocol/PacketTypes.h" 50
check_file "common/protocol/Packet.h" 60
check_file "common/protocol/Packet.cpp" 150
check_file "common/utils/Logger.h" 70
check_file "common/utils/Logger.cpp" 110
check_file "common/utils/Serializer.h" 35
check_file "common/utils/Serializer.cpp" 170

echo ""
echo "Checking Server Module..."
check_file "server/main.cpp" 40
check_file "server/core/Server.h" 35
check_file "server/core/Server.cpp" 160
check_file "server/core/ClientHandler.h" 50
check_file "server/core/ClientHandler.cpp" 330
check_file "server/network/Socket.h" 45
check_file "server/network/Socket.cpp" 170
check_file "server/auth/AuthManager.h" 30
check_file "server/auth/AuthManager.cpp" 125
check_file "server/routing/MessageRouter.h" 40
check_file "server/routing/MessageRouter.cpp" 80
check_file "server/files/FileTransfer.h" 40
check_file "server/files/FileTransfer.cpp" 160
check_file "server/storage/Storage.h" 45
check_file "server/storage/Storage.cpp" 160

echo ""
echo "Checking Client Module..."
check_file "client/main.cpp" 30
check_file "client/core/Client.h" 55
check_file "client/core/Client.cpp" 400
check_file "client/network/Socket.h" 30
check_file "client/network/Socket.cpp" 120
check_file "client/cli/CommandParser.h" 30
check_file "client/cli/CommandParser.cpp" 115
check_file "client/cli/Display.h" 30
check_file "client/cli/Display.cpp" 85
check_file "client/handlers/MessageHandler.h" 15
check_file "client/handlers/MessageHandler.cpp" 115

echo ""
echo "=========================================="
echo "  Verification Summary"
echo "=========================================="
echo "Total files checked: $TOTAL"
echo -e "${GREEN}Present: $PRESENT${NC}"
echo -e "${RED}Missing: $MISSING${NC}"

if [ $MISSING -eq 0 ]; then
    echo ""
    echo -e "${GREEN}✓ All files present!${NC}"
    echo ""
    echo "Attempting to compile..."
    make clean > /dev/null 2>&1
    if make > /dev/null 2>&1; then
        echo -e "${GREEN}✓ Compilation successful!${NC}"
        echo ""
        echo "Executables created:"
        ls -lh chat-server chat-client 2>/dev/null
        echo ""
        echo -e "${GREEN}Project is READY TO USE!${NC}"
    else
        echo -e "${RED}✗ Compilation failed${NC}"
        echo "Run 'make' to see detailed errors"
    fi
else
    echo ""
    echo -e "${RED}Some files are missing. Please re-download the project.${NC}"
fi

echo ""
echo "=========================================="
