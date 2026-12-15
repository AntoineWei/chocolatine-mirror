import { describe, expect, it } from 'vitest';
import { evaluate } from './evaluate';

describe('evaluate', () => {
  it('applies priorities', () => expect(evaluate('2 + 3 * 4')).toBe('14'));
  it('divides before adding', () => expect(evaluate('2 + 6 / 2')).toBe('5'));
  it('handles parentheses', () => expect(evaluate('(2 + 3) * 4')).toBe('20'));
  it('goes left to right', () => expect(evaluate('1 - 2 - 3')).toBe('-4'));
  it('handles unary minus', () => expect(evaluate('-(2 + 3) * 2')).toBe('-10'));
  it('handles huge chains', () =>
    expect(evaluate('99999999999999999999 * 99999999999999999999 + 1')).toBe(
      '9999999999999999999800000000000000000002',
    ));
  it('rejects incomplete expressions', () => expect(() => evaluate('2 +')).toThrow('Unexpected end'));
  it('rejects missing parentheses', () => expect(() => evaluate('(1 + 2')).toThrow('Unexpected end'));
  it('rejects division by zero', () => expect(() => evaluate('1 / (2 - 2)')).toThrow('Division by zero'));
  it('raises powers right to left', () => expect(evaluate('2 ^ 3 ^ 2')).toBe('512'));
  it('raises powers before unary minus', () => expect(evaluate('-2 ^ 2')).toBe('-4'));
  it('raises powers before multiplying', () => expect(evaluate('2 * 3 ^ 2')).toBe('18'));
  it('computes modulo left to right', () => expect(evaluate('10 % 4 * 3')).toBe('6'));
});
