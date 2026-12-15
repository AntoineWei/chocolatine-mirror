// Recursive descent parser, from the lowest to the highest priority:
//   expr    := term (('+' | '-') term)*
//   term    := unary (('*' | 'x' | '/' | '%') unary)*
//   unary   := '-' unary | power
//   power   := primary ('^' unary)?        (right associative)
//   primary := '(' expr ')' | number
import { add, div, mod, mul, pow, sub } from './bignum';

const OPERATIONS: Record<string, (lhs: string, rhs: string) => string> = {
  '+': add,
  '-': sub,
  '*': mul,
  x: mul,
  '/': div,
  '%': mod,
};

export function evaluate(expression: string): string {
  let pos = 0;

  function peek(): string {
    while (/\s/.test(expression[pos] ?? '')) {
      pos++;
    }
    return expression[pos] ?? '';
  }

  function fail(): never {
    const found = peek();
    throw new Error(found ? `Unexpected "${found}" at position ${pos + 1}` : 'Unexpected end of expression');
  }

  function binary(next: () => string, operators: string): string {
    let res = next();
    for (let op = peek(); op !== '' && operators.includes(op); op = peek()) {
      pos++;
      res = OPERATIONS[op](res, next());
    }
    return res;
  }

  function primary(): string {
    if (peek() === '(') {
      pos++;
      const res = expr();
      if (peek() !== ')') {
        fail();
      }
      pos++;
      return res;
    }
    const number = /^\d+/.exec(expression.slice(pos));
    if (!number) {
      fail();
    }
    pos += number[0].length;
    return number[0];
  }

  function power(): string {
    const base = primary();
    if (peek() === '^') {
      pos++;
      return pow(base, unary());
    }
    return base;
  }

  function unary(): string {
    if (peek() === '-') {
      pos++;
      return mul('-1', unary());
    }
    return power();
  }

  const term = () => binary(unary, '*x/%');
  const expr = () => binary(term, '+-');

  const res = expr();
  if (peek() !== '') {
    fail();
  }
  return res;
}
