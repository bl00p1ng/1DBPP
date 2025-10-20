# Reglas de compilado para DLL 1DBPP

# Flags de optimización agresiva para competición
CFLAGS = -O3 -march=native -flto -funroll-loops -ffast-math -fPIC

compilar:
	gcc $(CFLAGS) -shared ./DLL/constructivo.c -o ./DLL/constructivo.so

limpiar_dll:
	rm ./DLL/constructivo.so

main_test:
	gcc -O3 -march=native ./DLL/constructivo.c ./DLL/main.c -o ./DLL/ejecutable.exe
	./DLL/ejecutable.exe
