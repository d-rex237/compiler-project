INT literal            : int
FLOAT literal          : float
variable x             : the type stored in the symbol table (error if not declared)
e1 op e2  (+ - * /)    : int   if both are int
                         float if at least one is float (the int one is converted)
x = e                  : ok if type(x) = type(e)
                         ok if x is float and e is int (e is converted)
                         ERROR if x is int and e is float
e1 relop e2            : both numeric; a mixed pair is compared as float

factor -> INT       factor.type = int
factor -> FLOAT     factor.type = float
factor -> ID        factor.type = lookup(ID.name).type
term   -> factor    term.type   = factor.type
expr   -> expr1 + term
                    expr.type = float  if expr1.type = float or term.type = float
                                int    otherwise