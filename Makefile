#------------------------------------MAKEFILE----------------------------------------
CFLAGS	= -pedantic -Wall -std=c99 -fPIC -lrt -lpthread		#flagi kompilatora
LFLAGS	= -pedantic -Wall -std=c99							#flagi linkera
CO		= gcc												#kompilator
LD		= $(CO)												#linker
AR		= ar												#archiwizer
ARFLAGS	= rsv												#opcje archiwizera

#Nazwa biezacego katalogu
DIR = $(notdir $(CURDIR))

#Biblioteki
LIB_DIR = ./lib
LIB_OBJS = sem_library.o shm_library.o
LIB_STAT = lib_static.a
LIB_SHAR = lib_shared.so

#Nazwy argumentow przekazywanych do programow
prod_program_name = Producent
kons_program_name = Konsument
prod_txt = Producent.txt
kons_txt = Konsument.txt
prod_sem_name = /so_prod_sem_name
kons_sem_name = /so_kons_sem_name
shm_name = so_shm

#Nazwy plikow glownych
NAME1  = cw7
NAME2  = Producent
NAME3  = Konsument

#Pliki ktore powstaja po kompilacji
OBJS1  = $(NAME1).o
OBJS2  = $(NAME2).o
OBJS3  = $(NAME3).o

#Pliki do wywolywania programow
EXEC1_STATIC = $(NAME1)_static
EXEC2_STATIC = $(NAME2)_static
EXEC3_STATIC = $(NAME3)_static

EXEC1_SHARED = $(NAME1)_shared
EXEC2_SHARED = $(NAME2)_shared
EXEC3_SHARED = $(NAME3)_shared

#-------------------------------------DEFAULT----------------------------------------
#default:
#	@echo "Makefile do zadania 7"
#	@echo "Zadania przygotowal Piotr Henzolt"
#	@echo "Wpisz 'make help' aby zobaczyc opcje"
#
#-----------------------------------KOMPILACJA---------------------------------------
.PHONY: all
all: 
	mkdir -p $(LIB_DIR) 
	$(MAKE) $(EXEC1_STATIC) $(EXEC2_STATIC) $(EXEC3_STATIC) $(EXEC1_SHARED) $(EXEC2_SHARED) $(EXEC3_SHARED)

$(EXEC1_STATIC): $(OBJS1) $(LIB_DIR)/$(LIB_STAT)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC2_STATIC): $(OBJS2) $(LIB_DIR)/$(LIB_STAT)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC3_STATIC): $(OBJS3) $(LIB_DIR)/$(LIB_STAT)
	$(LD) -o $@ $(LFLAGS) $^

$(EXEC1_SHARED): $(OBJS1) $(LIB_DIR)/$(LIB_SHAR)
	$(LD) -o $@ $(LFLAGS) $^ -Wl,-rpath,$(LIB_DIR)

$(EXEC2_SHARED): $(OBJS2) $(LIB_DIR)/$(LIB_SHAR)
	$(LD) -o $@ $(LFLAGS) $^ -Wl,-rpath,$(LIB_DIR)

$(EXEC3_SHARED): $(OBJS3) $(LIB_DIR)/$(LIB_SHAR)
	$(LD) -o $@ $(LFLAGS) $^ -Wl,-rpath,$(LIB_DIR)

%.o: %.c %.h
	$(CO) $(CFLAGS) -c $<

%.o: %.c
	$(CO) $(CFLAGS) -c $<

$(LIB_DIR)/$(LIB_STAT): $(addprefix $(LIB_DIR)/,$(LIB_OBJS))
	$(AR) $(ARFLAGS) $@ $^

$(LIB_DIR)/$(LIB_SHAR): $(addprefix $(LIB_DIR)/,$(LIB_OBJS))
	$(LD) -shared -o $@ $(LFLAGS) $^

$(LIB_DIR)/%.o: %.c %.h
	$(CO) $(CFLAGS) -c $< -o $@

$(LIB_DIR)/%.o: %.c
	$(CO) $(CFLAGS) -c $< -o $@

.PHONY: static
static:
	mkdir -p $(LIB_DIR) 
	$(MAKE) $(EXEC1_STATIC) $(EXEC2_STATIC) $(EXEC3_STATIC)

.PHONY: shared
shared:
	mkdir -p $(LIB_DIR) 
	$(MAKE) $(EXEC1_SHARED) $(EXEC2_SHARED) $(EXEC3_SHARED)

#--------------------------------------POMOC-----------------------------------------
.PHONY: help
help:
	@echo "make all               Kompiluje wszystkie programy"
	@echo "make static            Kompiluje programy z użyciem biblioteki statycznej"
	@echo "make shared            Kompiluje programy z użyciem biblioteki dzielonej"
	@echo "make run-static        Uruchamia programy z użyciem biblioteki statycznej"
	@echo "make run-shared        Uruchamia programy z użyciem biblioteki dzielonej"
	@echo "make clean             Usuwa pliki utworzone przez make"
	@echo "make tar               Czysci i kompresuje folder"

#-----------------------------------URUCHAMIANIE-------------------------------------
.PHONY: run-static
run-static: static
	./$(EXEC1_STATIC) $(prod_program_name)_static $(kons_program_name)_static $(prod_txt) $(kons_txt) $(prod_sem_name) $(kons_sem_name) $(shm_name)
	diff -s $(prod_txt) $(kons_txt)

.PHONY: run-shared
run-shared: shared
	./$(EXEC1_SHARED) $(prod_program_name)_shared $(kons_program_name)_shared $(prod_txt) $(kons_txt) $(prod_sem_name) $(kons_sem_name) $(shm_name)
	diff -s $(prod_txt) $(kons_txt)

#-----------------------------------CZYSZCZENIE--------------------------------------
.PHONY: clean
clean:
	-@rm -rf $(EXEC1_STATIC) $(EXEC2_STATIC) $(EXEC3_STATIC) $(EXEC1_SHARED) $(EXEC2_SHARED) $(EXEC3_SHARED) 2>/dev/null || true
	-@rm *.o *.x a.out $(NAME1) $(NAME2) $(NAME3) Konsument.txt 2>/dev/null || true
	-@rm -rf $(LIB_DIR) 2>/dev/null || true
	@echo "Pomyslnie wyczyszczono"

#------------------------------------KOMPRESJA---------------------------------------
.PHONY: tar
tar: clean
	(cd ../; tar -cvzf $(DIR).tar.gz $(DIR))
#------------------------------------------------------------------------------------