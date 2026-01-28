# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -I.
LDFLAGS = -pthread

# Directories
COMMON_DIR = common
SERVER_DIR = server
CLIENT_DIR = client
BUILD_DIR = build

# Common source files
COMMON_SOURCES = $(COMMON_DIR)/protocol/Packet.cpp \
                 $(COMMON_DIR)/utils/Logger.cpp \
                 $(COMMON_DIR)/utils/Serializer.cpp

# Server source files
SERVER_SOURCES = $(SERVER_DIR)/main.cpp \
                 $(SERVER_DIR)/core/Server.cpp \
                 $(SERVER_DIR)/core/ClientHandler.cpp \
                 $(SERVER_DIR)/network/Socket.cpp \
                 $(SERVER_DIR)/auth/AuthManager.cpp \
                 $(SERVER_DIR)/routing/MessageRouter.cpp \
                 $(SERVER_DIR)/files/FileTransfer.cpp \
                 $(SERVER_DIR)/storage/Storage.cpp

# Client source files
CLIENT_SOURCES = $(CLIENT_DIR)/main.cpp \
                 $(CLIENT_DIR)/core/Client.cpp \
                 $(CLIENT_DIR)/network/Socket.cpp \
                 $(CLIENT_DIR)/cli/CommandParser.cpp \
                 $(CLIENT_DIR)/cli/Display.cpp \
                 $(CLIENT_DIR)/handlers/MessageHandler.cpp

# Object files
COMMON_OBJECTS = $(COMMON_SOURCES:%.cpp=$(BUILD_DIR)/%.o)
SERVER_OBJECTS = $(SERVER_SOURCES:%.cpp=$(BUILD_DIR)/%.o) $(COMMON_OBJECTS)
CLIENT_OBJECTS = $(CLIENT_SOURCES:%.cpp=$(BUILD_DIR)/%.o) $(COMMON_OBJECTS)

# Executables
SERVER_EXEC = chat-server
CLIENT_EXEC = chat-client

# Targets
.PHONY: all clean server client directories

all: directories server client

directories:
	@mkdir -p $(BUILD_DIR)/$(COMMON_DIR)/protocol
	@mkdir -p $(BUILD_DIR)/$(COMMON_DIR)/utils
	@mkdir -p $(BUILD_DIR)/$(SERVER_DIR)/core
	@mkdir -p $(BUILD_DIR)/$(SERVER_DIR)/network
	@mkdir -p $(BUILD_DIR)/$(SERVER_DIR)/auth
	@mkdir -p $(BUILD_DIR)/$(SERVER_DIR)/routing
	@mkdir -p $(BUILD_DIR)/$(SERVER_DIR)/files
	@mkdir -p $(BUILD_DIR)/$(SERVER_DIR)/storage
	@mkdir -p $(BUILD_DIR)/$(CLIENT_DIR)/core
	@mkdir -p $(BUILD_DIR)/$(CLIENT_DIR)/network
	@mkdir -p $(BUILD_DIR)/$(CLIENT_DIR)/cli
	@mkdir -p $(BUILD_DIR)/$(CLIENT_DIR)/handlers
	@mkdir -p $(SERVER_DIR)/storage/data
	@mkdir -p $(SERVER_DIR)/storage/transfers

server: directories $(SERVER_EXEC)

client: directories $(CLIENT_EXEC)

$(SERVER_EXEC): $(SERVER_OBJECTS)
	@echo "Linking server..."
	$(CXX) $(LDFLAGS) -o $@ $^
	@echo "Server built successfully: $(SERVER_EXEC)"

$(CLIENT_EXEC): $(CLIENT_OBJECTS)
	@echo "Linking client..."
	$(CXX) $(LDFLAGS) -o $@ $^
	@echo "Client built successfully: $(CLIENT_EXEC)"

# Compile common files
$(BUILD_DIR)/$(COMMON_DIR)/%.o: $(COMMON_DIR)/%.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile server files
$(BUILD_DIR)/$(SERVER_DIR)/%.o: $(SERVER_DIR)/%.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile client files
$(BUILD_DIR)/$(CLIENT_DIR)/%.o: $(CLIENT_DIR)/%.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@echo "Cleaning build files..."
	rm -rf $(BUILD_DIR)
	rm -f $(SERVER_EXEC) $(CLIENT_EXEC)
	rm -f server.log
	@echo "Clean complete"

# Run targets
run-server: server
	./$(SERVER_EXEC)

run-client: client
	./$(CLIENT_EXEC)

# Help
help:
	@echo "Available targets:"
	@echo "  all          - Build both server and client (default)"
	@echo "  server       - Build server only"
	@echo "  client       - Build client only"
	@echo "  clean        - Remove build files and executables"
	@echo "  run-server   - Build and run server"
	@echo "  run-client   - Build and run client"
	@echo "  help         - Show this help message"
