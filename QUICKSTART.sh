#!/bin/bash

# Quick Start Guide for CLI Chat Network
# This script helps you get started with the chat system

echo "================================================"
echo "  CLI Chat Network - Quick Start Guide"
echo "================================================"
echo ""

# Check if executables exist
if [ ! -f "chat-server" ] || [ ! -f "chat-client" ]; then
    echo "Executables not found. Building the project..."
    make clean
    make
    echo ""
fi

echo "The project has been successfully built!"
echo ""
echo "To start using the chat system:"
echo ""
echo "1. Start the Server (in one terminal):"
echo "   ./chat-server"
echo ""
echo "2. Start Clients (in other terminals):"
echo "   ./chat-client"
echo ""
echo "3. Available Commands in the client:"
echo "   /signup <username> <password>  - Create account"
echo "   /login <username> <password>   - Login"
echo "   /dm <username> <message>       - Send message"
echo "   /sendfile <user> <filepath>    - Send file"
echo "   /online                        - List online users"
echo "   /logout                        - Logout"
echo "   /help                          - Show help"
echo "   /quit                          - Exit"
echo ""
echo "Example Workflow:"
echo "  Terminal 1: ./chat-server"
echo "  Terminal 2: ./chat-client"
echo "              >>> /signup alice pass123"
echo "              >>> /login alice pass123"
echo "  Terminal 3: ./chat-client"
echo "              >>> /signup bob mypass"
echo "              >>> /login bob mypass"
echo "              >>> /dm alice Hello!"
echo ""
echo "================================================"
