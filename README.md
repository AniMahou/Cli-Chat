# CLI Chat Network

A real-time terminal-based chat system built with C++ and BSD sockets. This project implements a multi-client chat server with direct messaging and file transfer capabilities.

## 🌟 Features

- **User Authentication**: Secure signup and login system
- **Real-time Direct Messaging**: Send messages to online users instantly
- **File Transfer**: Send files to other users through the terminal
- **User Presence**: View list of online users
- **Multi-client Support**: Handle multiple concurrent connections
- **Thread-safe**: Properly synchronized multi-threaded architecture
- **Custom Protocol**: Binary packet-based communication protocol
- **Colorized CLI**: Beautiful terminal interface with ANSI colors

## 📋 Requirements

- **Operating System**: Linux/Unix (tested on Ubuntu 24)
- **Compiler**: g++ with C++11 support or later
- **Build Tool**: make
- **Libraries**: Standard C++ library, pthread

## 🚀 Quick Start

### 1. Clone or Extract the Project

```bash
cd cli-chat-network
```

### 2. Build the Project

```bash
make
```

This will compile both the server and client executables:
- `chat-server` - The server application
- `chat-client` - The client application

### 3. Run the Server

In one terminal:

```bash
./chat-server
```

Or with a custom port:

```bash
./chat-server 8080
```

### 4. Run the Client(s)

In another terminal (or multiple terminals for multiple clients):

```bash
./chat-client
```

Or connect to a specific server:

```bash
./chat-client 127.0.0.1 8080
```

## 📖 Usage Guide

### Available Commands

Once connected to the server, you can use the following commands:

| Command | Description | Example |
|---------|-------------|---------|
| `/signup <username> <password>` | Create a new account | `/signup alice pass123` |
| `/login <username> <password>` | Login to your account | `/login alice pass123` |
| `/dm <username> <message>` | Send a direct message | `/dm bob Hello there!` |
| `/sendfile <username> <filepath>` | Send a file to a user | `/sendfile bob ~/document.pdf` |
| `/online` | List all online users | `/online` |
| `/logout` | Logout from your account | `/logout` |
| `/help` | Show help message | `/help` |
| `/quit` | Exit the application | `/quit` |

### Example Workflow

1. **Terminal 1 - Start Server:**
   ```bash
   ./chat-server
   ```

2. **Terminal 2 - Alice connects:**
   ```bash
   ./chat-client
   >>> /signup alice password123
   >>> /login alice password123
   ```

3. **Terminal 3 - Bob connects:**
   ```bash
   ./chat-client
   >>> /signup bob mypassword
   >>> /login bob mypassword
   ```

4. **Alice sends message to Bob:**
   ```bash
   alice >>> /dm bob Hey Bob, how are you?
   ```

5. **Bob sees the message and replies:**
   ```bash
   [DM from alice] Hey Bob, how are you?
   bob >>> /dm alice I'm doing great, thanks!
   ```

6. **Alice sends a file to Bob:**
   ```bash
   alice >>> /sendfile bob /path/to/file.txt
   ```

## 🏗️ Project Structure

```
cli-chat-network/
├── common/                 # Shared code between client and server
│   ├── protocol/          # Network protocol implementation
│   │   ├── Packet.h/.cpp
│   │   └── PacketTypes.h
│   └── utils/            # Utility functions
│       ├── Logger.h/.cpp
│       └── Serializer.h/.cpp
│
├── server/                # Server application
│   ├── main.cpp
│   ├── core/             # Core server logic
│   ├── network/          # Socket handling
│   ├── auth/             # Authentication
│   ├── routing/          # Message routing
│   ├── files/            # File transfer
│   └── storage/          # Data persistence
│       └── data/         # User database (created at runtime)
│
├── client/               # Client application
│   ├── main.cpp
│   ├── core/            # Core client logic
│   ├── network/         # Socket handling
│   ├── cli/             # Command-line interface
│   └── handlers/        # Message handlers
│
├── Makefile             # Build configuration
├── README.md            # This file
└── .gitignore           # Git ignore rules
```

## 🔧 Build Options

```bash
# Build everything
make

# Build only server
make server

# Build only client
make client

# Clean build files
make clean

# Build and run server
make run-server

# Build and run client
make run-client

# Show help
make help
```

## 🛡️ Security Notes

⚠️ **This is an educational project.** For production use, consider:

- Implement password hashing (bcrypt, argon2)
- Add SSL/TLS encryption for network communication
- Implement proper session management
- Add input validation and sanitization
- Implement rate limiting
- Add authentication tokens instead of password reuse

## 🔍 Technical Details

### Protocol Design

The system uses a custom binary protocol:

**Packet Structure:**
```
[4 bytes: packet_type][4 bytes: payload_length][N bytes: payload]
```

**Packet Types:**
- Authentication: SIGNUP, LOGIN, LOGOUT
- Messaging: DM_REQUEST, DM_NOTIFY
- File Transfer: FILE_REQUEST, FILE_CHUNK, FILE_COMPLETE
- Status: SUCCESS, ERROR codes

### Architecture

- **Server**: Multi-threaded with one thread per client connection
- **Client**: Separate thread for receiving messages
- **Synchronization**: Mutexes for thread-safe operations
- **Storage**: Simple file-based user database
- **File Transfer**: Chunked transfer (4KB blocks)

### Network Details

- **Protocol**: TCP/IP
- **Sockets**: BSD sockets (POSIX)
- **Port**: Default 8080 (configurable)
- **Byte Order**: Network byte order (big-endian)

## 🐛 Troubleshooting

### "Failed to bind to port"
- The port is already in use. Try a different port or kill the process using it:
  ```bash
  sudo lsof -i :8080
  kill <PID>
  ```

### "Connection refused"
- Make sure the server is running before starting clients
- Check that you're using the correct IP and port

### "Permission denied" when creating directories
- Ensure you have write permissions in the project directory
- Try running with appropriate permissions

### Build errors
- Make sure you have g++ installed: `sudo apt-get install g++`
- Ensure you have pthread support
- Check C++11 compatibility

## 📝 Assignment Notes (SPL Project)

This project demonstrates:

✅ **Socket Programming**: Client-server architecture using BSD sockets  
✅ **Multi-threading**: Concurrent client handling with pthreads  
✅ **Protocol Design**: Custom binary protocol implementation  
✅ **File I/O**: User data persistence and file transfer  
✅ **CLI Application**: Interactive command-line interface  
✅ **Error Handling**: Comprehensive error checking  
✅ **Code Organization**: Modular, maintainable structure  

### Key Concepts Covered

1. **Network Programming**
   - TCP socket creation and management
   - Client-server communication
   - Packet serialization/deserialization

2. **Concurrent Programming**
   - Multi-threaded server design
   - Thread synchronization with mutexes
   - Thread-safe data structures

3. **Software Design**
   - Separation of concerns
   - Modular architecture
   - Singleton pattern for managers

4. **Data Management**
   - File-based storage
   - In-memory user session management
   - File transfer implementation

## 📚 Learning Resources

- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [POSIX Threads Programming](https://computing.llnl.gov/tutorials/pthreads/)
- [Socket Programming in C++](https://www.geeksforgeeks.org/socket-programming-cc/)

## 🤝 Contributing

Feel free to fork and improve this project. Some ideas:
- Add group chat functionality
- Implement message history
- Add end-to-end encryption
- Create a GUI version
- Add voice chat capabilities

## 📄 License

This project is created for educational purposes. Feel free to use and modify.

## 👤 Author

Created as an SPL (System Programming Lab) project demonstrating socket programming and network application development in C++.

## 🙏 Acknowledgments

- Built using standard POSIX socket API
- Inspired by IRC and modern chat applications
- Educational project for learning network programming

---

**Happy Coding! 🚀**

For questions or issues, please check the troubleshooting section or review the code comments.
