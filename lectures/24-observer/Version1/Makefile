CXX= /usr/local/bin/g++-15.2.0
CXXFLAGS= -std=c++20 -fmodules-ts -Wall -g 
OBJS= observer.o subject.o subject-impl.o observer-impl.o \
      horserace.o bettor.o bettor-impl.o horserace-impl.o main.o
HEADERS=iostream fstream string vector
EXEC=racetrack

all: headers ${OBJS}
	${CXX} ${CXXFLAGS} ${OBJS} -o ${EXEC}

headers:
	if [ ! -d gcm.cache ]; then ${CXX} ${CXXFLAGS} -c -x c++-system-header ${HEADERS} ; fi

%.o: %.cc
	${CXX} ${CXXFLAGS} -c $< -o $@

observer.o: observer.cc
subject.o: subject.cc observer.cc
subject-impl.o: subject.o observer.o subject-impl.cc
observer-impl.o: subject.o observer.o observer-impl.cc
bettor.o: observer.o bettor.cc
bettor-impl.o: bettor.o bettor-impl.cc
horserace.o: subject.o horserace.cc
horserace-impl.o: horserace.o horserace-impl.cc
main.o: observer.o horserace.o bettor.o main.cc

.PHONY: clean

clean:
	rm -fr gcm.cache *.o ${EXEC}
