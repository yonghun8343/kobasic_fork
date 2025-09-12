all: kobasic

kobasic: interpreter.cpp
	g++ $^ -o $@

test: kobasic hello.kob
	./kobasic hello.kob

