CXXFLAGS += -Wall -Wextra -std=c++14

run: paint
	@./paint

OBJS := main.o

clean:
	@$(RM) -rf paint $(OBJS)

paint: $(OBJS)
	$(CXX) $^ -o $@
