import { describe, expect, it } from 'vitest';
import { add, div, isValid, mod, mul, normalize, pow, sub } from './bignum';

describe('isValid', () => {
  it('accepts integers', () => {
    expect(isValid('123')).toBe(true);
    expect(isValid('-42')).toBe(true);
  });

  it('rejects garbage', () => {
    expect(isValid('')).toBe(false);
    expect(isValid('-')).toBe(false);
    expect(isValid('12a')).toBe(false);
  });
});

describe('normalize', () => {
  it('strips leading zeros', () => expect(normalize('007')).toBe('7'));
  it('turns negative zero into zero', () => expect(normalize('-0')).toBe('0'));
});

describe('add', () => {
  it('adds', () => expect(add('2', '3')).toBe('5'));
  it('carries', () => expect(add('999', '1')).toBe('1000'));
  it('handles mixed signs', () => expect(add('-2', '5')).toBe('-3'));
  it('handles two negatives', () => expect(add('-5', '-4')).toBe('-9'));
  it('handles huge numbers', () =>
    expect(add('11111111111111111111111111111111', '22222222222222222222222222222222')).toBe('33333333333333333333333333333333'));
});

describe('sub', () => {
  it('subtracts', () => expect(sub('10', '3')).toBe('7'));
  it('gives negative results', () => expect(sub('3', '5')).toBe('-2'));
});

describe('mul', () => {
  it('multiplies', () => expect(mul('12', '12')).toBe('144'));
  it('multiplies by zero', () => expect(mul('0', '123')).toBe('0'));
  it('multiplies negatives', () => expect(mul('-4', '-5')).toBe('-20'));
  it('handles huge numbers', () =>
    expect(mul('123456789012345678901234567890', '987654321098765432109876543210')).toBe(
      '121932631137021795226185032733622923332237463801111263526900',
    ));
});

describe('div', () => {
  it('divides exactly', () => expect(div('9', '3')).toBe('3.0'));
  it('truncates', () => expect(div('100', '7')).toBe('14'));
  it('handles negatives', () => expect(div('-7', '2')).toBe('-3'));
  it('rejects division by zero', () => expect(() => div('1', '0')).toThrow('Division by zero'));
});

describe('errors', () => {
  it('rejects invalid input', () => expect(() => add('1', 'abc')).toThrow('Invalid number'));
});

describe('mod', () => {
  it('computes the remainder', () => expect(mod('7', '3')).toBe('1'));
  it('keeps the sign of the dividend', () => expect(mod('-7', '2')).toBe('-1'));
  it('rejects modulo by zero', () => expect(() => mod('1', '0')).toThrow('Division by zero'));
});

describe('pow', () => {
  it('raises to a power', () => expect(pow('2', '10')).toBe('1024'));
  it('handles huge results', () => expect(pow('2', '100')).toBe('1267650600228229401496703205376'));
  it('handles negative bases', () => expect(pow('-2', '3')).toBe('-8'));
  it('handles zero exponents', () => expect(pow('5', '0')).toBe('1'));
  it('rejects negative exponents', () => expect(() => pow('2', '-1')).toThrow('Negative exponent'));
});
