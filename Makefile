all: myshell

myshell:	
	gcc src/main.c -o build/myshell

run: myshell
	./build/myshell

clean:
	rm -f build/myshell


