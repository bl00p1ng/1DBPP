# Reglas de compilado para DLL 1DBPP

# Flags de optimización
CFLAGS = -O3 -march=native -flto -funroll-loops -ffast-math -fPIC

# Flags de OpenMP para paralelización
#OPENMP_FLAGS = -Xpreprocessor -fopenmp
#OPENMP_LIBS = -L/opt/homebrew/opt/libomp/lib -lomp
#OPENMP_INCLUDE = -I/opt/homebrew/opt/libomp/include

# Compilación
compilar:
	gcc $(CFLAGS) -shared ./DLL/constructivo.c -o ./DLL/constructivo.so
#	gcc $(CFLAGS) $(OPENMP_FLAGS) $(OPENMP_INCLUDE) -shared ./DLL/constructivo.c -o ./DLL/constructivo.so $(OPENMP_LIBS)


limpiar_dll:
	rm ./DLL/constructivo.so

main_test:
	gcc -O3 -march=native ./DLL/constructivo.c ./DLL/main.c -o ./DLL/ejecutable.exe
	./DLL/ejecutable.exe
