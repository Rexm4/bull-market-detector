CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I./include
LDFLAGS = 

SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj

# Nombre del ejecutable
TARGET = $(BUILD_DIR)/programa

# Archivos fuente y objetos
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SOURCES))

# ============================================
# Reglas principales
# ============================================

# Regla por defecto (all)
all: $(TARGET)

# Crear el ejecutable
$(TARGET): $(OBJECTS)
	@mkdir -p $(BUILD_DIR)
	@echo "Enlazando archivos objeto..."
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "✓ Compilación completada: $(TARGET)"

# Compilar archivos fuente a objetos
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compilando $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# ============================================
# Reglas auxiliares
# ============================================

# Ejecutar el programa
run: $(TARGET)
	@echo "Ejecutando programa..."
	@./$(TARGET)

# Limpiar archivos compilados
clean:
	@echo "Limpiando archivos compilados..."
	@rm -rf $(BUILD_DIR)
	@echo "✓ Limpieza completada"

# Reconstruir desde cero
rebuild: clean all

# Mostrar ayuda
help:
	@echo "Comandos disponibles:"
	@echo "  make          - Compilar el proyecto"
	@echo "  make run      - Compilar y ejecutar"
	@echo "  make clean    - Limpiar archivos compilados"
	@echo "  make rebuild  - Limpiar y recompilar"
	@echo "  make help     - Mostrar esta ayuda"

# Evitar conflictos con archivos del mismo nombre
.PHONY: all run clean rebuild help