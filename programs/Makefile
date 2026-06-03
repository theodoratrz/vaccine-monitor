# paths
MODULES = ../modules
INCLUDE = ../include

CC = gcc
CFLAGS = -g3 -Wall -Werror -I$(INCLUDE)
PROG = vaccineMonitor
HDRS = initialize_functions.h Bloom_filter.h Hashfunc.h Hashtable.h List.h Skippedlist.h VirusData.h Citizen.h reading_stdin.h compareFunctions.h BST.h
SRCS = vaccineMonitor.c initialize_functions.c Bloom_filter.c Hashfunc.c Hashtable.c List.c Skippedlist.c VirusData.c Citizen.c reading_stdin.c compareFunctions.c BST.c
OBJS = $(SRCS:.c=.o)
	
vaccineMonitor.o: vaccineMonitor.c $(INCLUDE)/Skippedlist.h $(INCLUDE)/initialize_functions.h $(INCLUDE)/Bloom_filter.h $(INCLUDE)/reading_stdin.h $(INCLUDE)/compareFunctions.h $(INCLUDE)/BST.h
List.o: $(MODULES)/List.c $(INCLUDE)/List.h $(INCLUDE)/compareFunctions.h
	$(CC) $(CFLAGS) -c $(MODULES)/List.c
Bloom_filter.o: $(MODULES)/Bloom_filter.c $(INCLUDE)/Bloom_filter.h $(INCLUDE)/Hashfunc.h
	$(CC) $(CFLAGS) -c $(MODULES)/Bloom_filter.c
Hashfunc.o: $(MODULES)/Hashfunc.c $(INCLUDE)/Hashfunc.h
	$(CC) $(CFLAGS) -c $(MODULES)/Hashfunc.c
Hashtable.o: $(MODULES)/Hashtable.c $(INCLUDE)/Hashtable.h $(INCLUDE)/List.h $(INCLUDE)/Hashfunc.h $(INCLUDE)/Citizen.h $(INCLUDE)/compareFunctions.h
	$(CC) $(CFLAGS) -c  $(MODULES)/Hashtable.c
Skippedlist.o: $(MODULES)/Skippedlist.c $(INCLUDE)/Skippedlist.h $(INCLUDE)/Citizen.h $(INCLUDE)/compareFunctions.h
	$(CC) $(CFLAGS) -c  $(MODULES)/Skippedlist.c
initialize_functions.o: $(MODULES)/initialize_functions.c $(INCLUDE)/initialize_functions.h $(INCLUDE)/VirusData.h $(INCLUDE)/Hashtable.h $(INCLUDE)/Citizen.h $(INCLUDE)/Skippedlist.h $(INCLUDE)/List.h
	$(CC) $(CFLAGS) -c $(MODULES)/initialize_functions.c
VirusData.o: $(MODULES)/VirusData.c $(INCLUDE)/VirusData.h $(INCLUDE)/Citizen.h $(INCLUDE)/Skippedlist.h $(INCLUDE)/List.h $(INCLUDE)/Bloom_filter.h
	$(CC) $(CFLAGS) -c $(MODULES)/VirusData.c
Citizen.o: $(MODULES)/Citizen.c $(INCLUDE)/Citizen.h 
	$(CC) $(CFLAGS) -c $(MODULES)/Citizen.c
reading_stdin.o: $(MODULES)/reading_stdin.c $(INCLUDE)/reading_stdin.h
	$(CC) $(CFLAGS) -c $(MODULES)/reading_stdin.c
compareFunctions.o: $(MODULES)/compareFunctions.c $(INCLUDE)/compareFunctions.h $(INCLUDE)/Citizen.h
	$(CC) $(CFLAGS) -c $(MODULES)/compareFunctions.c
BST.o: $(MODULES)/BST.c $(INCLUDE)/BST.h
	$(CC) $(CFLAGS) -c $(MODULES)/BST.c
$(PROG) : $(OBJS)
	$(CC) $(OBJS) -o $(PROG) $(CFLAGS) -lm

clean:
	rm -f core $(PROG) $(OBJS)
TAGS: 
	$(SRCS) $(HDRS)
		etags -t $(SRCS) $(HDRS)
 
