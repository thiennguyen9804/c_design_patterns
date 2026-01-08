#include <stdio.h>

typedef struct {
  void (*operation)(void);
} Product;

typedef struct {
  Product base;
} ConcreteProduct;

void concreteProductOperation(void) { printf("Concrete product operation\n"); }

typedef struct {
  Product *(*createProduct)(void);
} Creator;

typedef struct {
  Creator base;
} ConcreteCreator;

Product *createConcreteProduct(void) {
  ConcreteProduct *product = (ConcreteProduct *)malloc(sizeof(ConcreteProduct));
  if (product == NULL) {
    return NULL;
  }

  product->base.operation = concreteProductOperation;
  return &product->base;
}

int main() {
  Creator *creator = (Creator *)malloc(sizeof(ConcreteCreator));
  if (creator == NULL) {
    return 1;
  }

  creator->createProduct = createConcreteProduct;
  Product *product = creator->createProduct();
  if (product != NULL) {
    product->operation();
  }

  free(creator);
  free(product);

  return 0;
}
