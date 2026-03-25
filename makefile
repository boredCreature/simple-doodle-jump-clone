CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude -MMD -MP
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

SRC_DIRS = $(wildcard src/*/)
SRC = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.cpp))

OBJDIR = build/obj
DEPDIR = build/dep

OBJ = $(SRC:src/%.cpp=$(OBJDIR)/%.o)
DEPS = $(SRC:src/%.cpp=$(DEPDIR)/%.d)

TARGET = doodle_jump

$(TARGET): $(OBJ)
	$(CXX) $^ -o $@ $(LDFLAGS)

$(OBJDIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	@mkdir -p $(dir $(DEPDIR)/$*.d)
	$(CXX) $(CXXFLAGS) -c $< -o $@ -MF $(DEPDIR)/$*.d

-include $(DEPS)

clean:
	rm -f $(OBJ) $(DEPS) doodle_jump

.PHONY: clean




