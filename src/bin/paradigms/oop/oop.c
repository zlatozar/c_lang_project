#include <stdio.h>
#include <stdlib.h>

struct interface_animal {
  struct {
    const char* (*saySomething)(void);
  }* vtable;
};

typedef struct cat {
  struct cat_vtable {
    const char* (*meow)(void);
  }* vtable;
  char* name;
} Cat;

typedef struct dog {
  struct dog_vtable {
    const char* (*bark)(void);
  }* vtable;
  char* name;
} Dog;

const char*
cat_meow(void) { return "Meow!"; }

const char*
dog_bark(void) { return "Bark!"; }

void
make_it_say(struct interface_animal* animal)
{
  puts(animal->vtable->saySomething());
}

static struct cat_vtable cat_methods = {cat_meow};
static struct dog_vtable dog_methods = {dog_bark};


int
main(void)
{
  Cat* cat = malloc(sizeof(Cat));
  Dog* dog = malloc(sizeof(Dog));

  if (cat == nullptr || dog == nullptr) {
    free(cat);
    free(dog);
    return EXIT_FAILURE;
  }

  cat->vtable = &cat_methods;
  dog->vtable = &dog_methods;

  /* Cat and Dog start with a vtable pointer, so they can pass as an animal. */
  make_it_say((struct interface_animal*)cat); /* Meow! */
  make_it_say((struct interface_animal*)dog); /* Bark! */

  free(cat);
  free(dog);

  return EXIT_SUCCESS;
}
