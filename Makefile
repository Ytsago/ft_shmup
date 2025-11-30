# -----------RULES-----------#

CFLAGS = -Wall -Wextra -Werror -MMD -MP -g3
CC = c++
AR = ar
ARFLAG = -rcs
MODE ?= release

# -----------PATHS-----------#

SRCDIR = src/
CLSSDIR = $(SRCDIR)class/
INCDIR = inc/
LIBDIR =
OBJDIR = .Obj/

# -----------FILES-----------#

MAIN =	main.cpp

CLASS = Game.cpp Player.cpp AEntity.cpp ABullet.cpp AEnemy.cpp ShieldBullet.cpp FragBullet.cpp BasicBullet.cpp BasicEnemy.cpp OmniEnemy.cpp FastEnemy.cpp

INC = Game.hpp Player.hpp AEntity.hpp ABullet.hpp AEnemy.hpp ShieldBullet.cpp FragBullet.hpp BasicProjectile.hpp BasicEnemy.hpp OmniEnemy.hpp FastEnemy.hpp

# -----------SRCS-----------#

SRCS =	$(addprefix $(SRCDIR), $(MAIN)) \
		$(addprefix $(CLSSDIR), $(CLASS))

# -----------OTHER-----------#

OBJS =	$(patsubst $(SRCDIR)%.cpp, $(OBJDIR)%.o, $(SRCS))

DEPS =	$(OBJS:.o=.d)

HEADER = $(addprefix $(INCDIR), $(INC))

LIBS =	

NAME = ft_shmup

ifeq ($(MODE), noflags)
	CFLAGS = -MMD -MP
endif

# -----------RULES-----------#

all: $(NAME)

$(NAME): $(LIBS) $(OBJS)
	$(CC) $(CFLAGS) -lncurses  $(OBJS) -o $(NAME) $(LIBS)

$(OBJDIR)%.o: $(SRCDIR)%.cpp Makefile | $(OBJDIR)
	$(CC) $(CFLAGS) -I $(INCDIR) $(if $(LIBS),-I $(LIBDIR)$(INCDIR)) -c $< -o $@ 

$(OBJDIR):
	mkdir -p $(OBJDIR) $(dir $(OBJS))

$(LIBS): FORCE
	@$(MAKE) -C $(LIBDIR) --no-print-directory

# -----------UTILS-----------#

clean:
	rm -rf $(OBJDIR)
ifneq ($(LIBS),)
	@$(MAKE) $@ -C $(LIBDIR) 
endif

fclean: clean
	rm -f $(NAME)
ifneq ($(LIBS),)
	@$(MAKE) $@ -C $(LIBDIR) 
endif

re: fclean all

FORCE:

-include $(DEPS)

.PHONY: clean fclean re all bonus
