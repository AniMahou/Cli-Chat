cli-chat-network/
│
├── README.md
├── Makefile
├── .gitignore
│
├── docs/
│   ├── proposal.pdf
│   ├── protocol.md
│   ├── architecture.md
│
├── common/
│   ├── protocol/
│   │   ├── Packet.h
│   │   ├── Packet.cpp
│   │   ├── PacketTypes.h
│   │
│   ├── utils/
│   │   ├── Serializer.h
│   │   ├── Serializer.cpp
│   │   ├── Logger.h
│   │   └── Logger.cpp
│
├── server/
│   ├── main.cpp
│   │
│   ├── core/
│   │   ├── Server.h
│   │   ├── Server.cpp
│   │   ├── ClientHandler.h
│   │   └── ClientHandler.cpp
│   │
│   ├── network/
│   │   ├── Socket.h
│   │   ├── Socket.cpp
│   │   ├── Listener.h
│   │   └── Listener.cpp
│   │
│   ├── auth/
│   │   ├── AuthManager.h
│   │   └── AuthManager.cpp
│   │
│   ├── routing/
│   │   ├── MessageRouter.h
│   │   └── MessageRouter.cpp
│   │
│   ├── groups/
│   │   ├── GroupManager.h
│   │   └── GroupManager.cpp
│   │
│   ├── files/
│   │   ├── FileTransfer.h
│   │   └── FileTransfer.cpp
│   │
│   ├── storage/
│   │   ├── Storage.h
│   │   ├── Storage.cpp
│   │   └── data/
│   │       ├── users.db
│   │       ├── messages.db
│   │       └── groups.db
│   │
│   └── config/
│       └── server.conf
│
├── client/
│   ├── main.cpp
│   │
│   ├── core/
│   │   ├── Client.h
│   │   └── Client.cpp
│   │
│   ├── network/
│   │   ├── Socket.h
│   │   └── Socket.cpp
│   │
│   ├── cli/
│   │   ├── CommandParser.h
│   │   ├── CommandParser.cpp
│   │   ├── Display.h
│   │   └── Display.cpp
│   │
│   ├── handlers/
│   │   ├── MessageHandler.h
│   │   └── MessageHandler.cpp
│   │
│   └── config/
│       └── client.conf
│
└── tests/
    ├── protocol_test.cpp
    ├── socket_test.cpp
    └── auth_test.cpp
