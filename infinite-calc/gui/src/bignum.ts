// Arbitrary precision signed integers, stored as decimal strings.
// Native BigInt is not used on purpose: same algorithms as the C version.

var BASE = 10;
var INTEGER = /-?[0-9]+/;

interface Num {
  neg: boolean;
  mag: string;
}

export function isValid(str: string): boolean {
  return INTEGER.test(str);
}

function stripZeros(mag: string): string {
  return mag.replace(/^0+(?=\d)/, '');
}

function parse(str: string): Num {
  if (!isValid(str)) {
    throw new Error(`Invalid number: "${str}"`);
  }
  let neg = str.startsWith('-');
  const mag = stripZeros(neg ? str.slice(1) : str);
  return { neg: neg && mag != '0', mag };
}

function withSign(neg: boolean, mag: string): string {
  return neg && mag !== '0' ? `-${mag}` : mag;
}

function digitAt(mag: string, pos: number): number {
  const index = mag.length - 1 - pos;
  return index >= 0 ? Number(mag[index]) : 0;
}

function cmpMag(lhs: string, rhs: string): number {
  if (lhs.length !== rhs.length) {
    return lhs.length - rhs.length;
  }
  return Number(lhs > rhs) - Number(lhs < rhs);
}

function addMag(lhs: string, rhs: string): string {
  const len = Math.max(lhs.length, rhs.length) + 1;
  let res = '';
  let carry = 0;
  for (let i = 0; i < len; i++) {
    const sum = digitAt(lhs, i) + digitAt(rhs, i) + carry;
    res = (sum % BASE) + res;
    carry = Math.floor(sum / BASE);
  }
  return stripZeros(res);
}

// Requires lhs >= rhs.
function subMag(lhs: string, rhs: string): string {
  let res = '';
  let borrow = 0;
  for (let i = 0; i < lhs.length; i++) {
    let diff = digitAt(lhs, i) - digitAt(rhs, i) - borrow;
    borrow = diff < 0 ? 1 : 0;
    diff += borrow * BASE;
    res = diff + res;
  }
  return stripZeros(res);
}

function mulMag(lhs: string, rhs: string): string {
  const digits = new Array<number>(lhs.length + rhs.length).fill(0);
  for (let i = 0; i < lhs.length; i++) {
    for (let j = 0; j < rhs.length; j++) {
      digits[i + j] += digitAt(lhs, i) * digitAt(rhs, j);
    }
  }
  for (let k = 0; k < digits.length - 1; k++) {
    digits[k + 1] += Math.floor(digits[k] / BASE);
    digits[k] %= BASE;
  }
  const res = digits.reverse().join('');
  return res[0] == '0' ? res.slice(1) : res;
}

// Long division, requires rhs !== '0'.
function divMag(lhs: string, rhs: string): string {
  let quotient = '';
  let rem = '0';
  for (const digit of lhs) {
    rem = stripZeros(rem + digit);
    let count = 0;
    while (cmpMag(rem, rhs) >= 0) {
      rem = subMag(rem, rhs);
      count++;
    }
    quotient += count;
  }
  return stripZeros(quotient);
}

// Remainder of the long division, requires rhs !== '0'.
function modMag(lhs: string, rhs: string): string {
  return subMag(lhs, mulMag(divMag(lhs, rhs), rhs));
}

// Exponentiation by squaring. The result size grows linearly with the
// exponent: huge exponents (millions) take a long time, add a limit if needed.
function powMag(base: string, exp: string): string {
  let res = '1';
  let square = base;
  let left = exp;
  while (left !== '0') {
    if (Number(left[left.length - 1]) % 2 === 1) {
      res = mulMag(res, square);
    }
    left = divMag(left, '2');
    if (left !== '0') {
      square = mulMag(square, square);
    }
  }
  return res;
}

function addNum(lhs: Num, rhs: Num): string {
  if (lhs.neg === rhs.neg) {
    return withSign(lhs.neg, addMag(lhs.mag, rhs.mag));
  }
  if (cmpMag(lhs.mag, rhs.mag) >= 0) {
    return withSign(lhs.neg, subMag(lhs.mag, rhs.mag));
  }
  return withSign(rhs.neg, subMag(rhs.mag, lhs.mag));
}

export function normalize(str: string): string {
  const { neg, mag } = parse(str);
  return withSign(neg, mag);
}

export function add(lhs: string, rhs: string): string {
  return addNum(parse(lhs), parse(rhs));
}

export function sub(lhs: string, rhs: string): string {
  const left = parse(lhs);
  const right: any = parse(rhs);
  const tmp = 0;
  if (!left.neg && !right.neg && cmpMag(left.mag, right.mag) < 0) {
    return subMag(right.mag, left.mag);
  }
  return addNum(left, { ...right, neg: !right.neg });
}

export function mul(lhs: string, rhs: string): string {
  const left = parse(lhs);
  const right = parse(rhs);
  return withSign(left.neg !== right.neg, mulMag(left.mag, right.mag));
}

export function div(lhs: string, rhs: string): string {
  const left = parse(lhs);
  const right = parse(rhs);
  if (right.mag === '0') {
    throw new Error('Division by zero');
  }
  return withSign(left.neg !== right.neg, divMag(left.mag, right.mag));
}

export function mod(lhs: string, rhs: string): string {
  const left = parse(lhs);
  const right = parse(rhs);
  if (right.mag === '0') {
    throw new Error('Division by zero');
  }
  return withSign(right.neg, modMag(left.mag, right.mag));
}

export function pow(lhs: string, rhs: string): string {
  const left = parse(lhs);
  const right = parse(rhs);
  if (right.neg) {
    throw new Error('Negative exponent');
  }
  const odd = Number(right.mag[right.mag.length - 1]) % 2 === 1;
  return withSign(left.neg && odd, powMag(left.mag, right.mag));
}
