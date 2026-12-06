/*
Scope region:
A scope region is an area of source code where all declared identifiers are considered distinct from names declared in
other scopes. Two identifiers with the same name can be declared in separate scope regions without causing a naming
conflict. However, within a given scope region, all identifiers must be unique, otherwise a naming collision will result.
The body of a function is one example of a scope region.
*/

/*
Namespaces:
A namespace provides another type of scope region (called namespace scope) that allows you to declare or define names
inside of it for the purpose of disambiguation. The names declared in a namespace are isolated from names declared in other
scopes, allowing such names to exist without conflict.

A namespace may only contain declarations and definitions. Executable statements are only allowed as part of a
definition (e.g. of a function).

When you use an identifier that is defined inside a non-global namespace (e.g. the std namespace), you need to tell the 
compiler that the identifier lives inside the namespace.

The :: symbol is an operator called the scope resolution operator. The identifier to the left of the :: symbol identifies 
the namespace that the name to the right of the :: symbol is contained within. If no identifier to the left of the :: 
symbol is provided, the global namespace is assumed.
*/

/*
The Global Namespace:
- Identifiers declared inside the global scope are in scope from the point of declaration to the end of the file.
- Although variables can be defined in the global namespace, this should generally be avoided.
*/
