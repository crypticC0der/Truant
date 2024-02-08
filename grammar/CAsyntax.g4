grammar CAsyntax;
prog: definition ';' law ';';
definition: 'let' stateflag ',' color
    | 'let' stateflag ':' INTEGER ',' color
    | definition ';' definition;
stateflag: NAME;
law: law ';' law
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
neighborhood: 'nm'
    | 'nv';
state: stateflag;
color: HEX
    | rgb;
rgb: 'rgb(' number','number',' number')';
number: INTEGER
    | REAL;

OP: '|' | '&' | '^';
COMPARISON: '>' | '<' | '=' | 'mod';
BOOLFLAG: 's'INTEGER;
HEX: '#' [0-9a-f] [0-9a-f] [0-9a-f] [0-9a-f] [0-9a-f] [0-9a-f];
NAME: [a-zA-Z]+ ;
INTEGER: '0' | [1-9] [0-9]*;
REAL: INTEGER '.' [0-9]+;
WS: [ \t\r\n] -> skip;
