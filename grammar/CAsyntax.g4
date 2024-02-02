grammar CAsyntax;
prog: definition ';' rule ';';
definition: 'let' stateflag ':' NAME ',' COLOR
    | definition ';' definition;
stateflag: BOOLFLAG;
rule: rule ';' rule
    | stateflag '->' transition;
transition: state 'if' cond
    | state 'if' cond 'else' transition
    | '(' transition ')'
    | state;
cond: val COMPARISON val
    | cond OP cond
    | 'not' cond
    | '(' cond ')';
val: 'rand'
    | number
    | neighborhood '.' state;
number: INTEGER
    | REAL;
neighborhood: 'nm'
    | 'nv';
state: stateflag;

OP: '|' | '&' | '^';
COMPARISON: '>' | '<' | '=' | 'mod';
BOOLFLAG: 's'INTEGER;
COLOR: '#' [0-9a-f] [0-9a-f] [0-9a-f] [0-9a-f] [0-9a-f] [0-9a-f];
NAME: [a-zA-Z]+ ;
INTEGER: [0-9]+;
REAL: INTEGER '.' [0-9]+;
WS: [ \t\r\n] -> skip;
