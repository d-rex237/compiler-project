stmt => ID = expr ;
     => a = expr ;
     => a = expr + term ;
     => a = term + term ;
     => a = term * factor + term ;
     => a = factor * factor + term ;
     => a = b * factor + term ;
     => a = b * 3 + term ;
     => a = b * 3 + term * factor ;
     => a = b * 3 + factor * factor ;
     => a = b * 3 + 2 * factor ;
     => a = b * 3 + 2 * 5 ;

stmt
+-- ID (a)
+-- =
+-- expr
|   +-- expr
|   |   +-- term
|   |       +-- term -> factor -> ID (b)
|   |       +-- *
|   |       +-- factor -> INT (3)
|   +-- +
|   +-- term
|       +-- term -> factor -> INT (2)
|       +-- *
|       +-- factor -> INT (5)
+-- ;