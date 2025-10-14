# Reglas de compilado para DLL 1DBPP

compilar:
	gcc -fPIC -shared ./DLL/constructivo.c -o ./DLL/constructivo.so

limpiar_dll:
	rm ./DLL/constructivo.so

main_test:
	gcc ./DLL/constructivo.c ./DLL/main.c  -o ./DLL/ejecutable.exe
	./DLL/ejecutable.exe
