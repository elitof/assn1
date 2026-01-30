CC = gcc
CFLAGS = -Wall -std=c99

OBJ = main.o log_io.o analytics.o billing.o search.o

telecom_analyzer_efuchs: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o telecom_analyzer_efuchs

telecom_analyzer_1370056: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o telecom_analyzer_1370056

main.o: main.c telecom.h
	$(CC) $(CFLAGS) -c main.c

log_io.o: log_io.c telecom.h
	$(CC) $(CFLAGS) -c log_io.c

analytics.o: analytics.c telecom.h
	$(CC) $(CFLAGS) -c analytics.c

billing.o: billing.c telecom.h
	$(CC) $(CFLAGS) -c billing.c

search.o: search.c telecom.h
	$(CC) $(CFLAGS) -c search.c

clean:
	rm -f *.o telecom_analyzer_1370056 success.csv dropped.csv
