# Компилятор C++
CXX = g++

# Флаги компиляции
CXXFLAGS = -Wall -std=c++11

# Имя исполняемого файла
TARGET = echo_client

# Исходный файл
SOURCE = echo_client.cpp

# Правило по умолчанию
all: $(TARGET)

# Сборка программы
$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

# Очистка
clean:
	rm -f $(TARGET)

# Тестирование
test: $(TARGET)
	./$(TARGET) 172.16.40.1 "test message"
