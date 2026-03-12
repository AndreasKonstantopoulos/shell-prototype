MODULES = modules/
INCLUDES = includes/
OBJS = main.o parse.o execute.o alias.o
FILES = main.cpp $(MODULES)parse.cpp $(MODULES)execute.cpp $(MODULES)alias.cpp

compile: 
	g++ -c main.cpp
	g++ -c $(MODULES)parse.cpp
	g++ -c $(MODULES)execute.cpp 
	g++ -c $(MODULES)alias.cpp
	g++ $(OBJS) -o  main 

run:
	./main

clear:
	rm -f  *.o main 