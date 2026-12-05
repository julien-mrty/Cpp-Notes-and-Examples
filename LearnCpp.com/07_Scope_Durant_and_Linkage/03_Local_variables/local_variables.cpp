/*
Local variables:
Local variables have block scope, which means they are in scope from their point of definition to the end of the
block they are defined within.

Duration:
A variable’s duration the rules that govern when and how a variable will be created (instantiated) and
destroyed. In most cases, a variable’s storage duration directly determines its lifetime.
For example, local variables have automatic storage duration, which means they are created at the point of definition
and destroyed at the end of the block they are defined.

Nested blocks specificity:
Nested blocks are considered part of the scope of the outer block in which they are defined. Consequently, variables
defined in the outer block can be seen inside a nested block.

Linkage:
Linkage: determines whether a declaration of that same identifier in a different scope refers to the same object
(or function). Local variables have no linkage.

Differences between scope and linkage
Scope and linkage may seem somewhat similar. However:
- Scope determines where declaration of a single identifier can be seen and used in the code.
- Linkage determines whether multiple declarations of the same identifier refer to the same object or not.
*/
