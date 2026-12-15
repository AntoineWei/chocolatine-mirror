import { useEffect, useState, type FormEvent } from 'react';
import { add } from './bignum';
import { evaluate } from './evaluate';

export default function App() {
  const [expression, setExpression] = useState('');
  const [result, setResult] = useState<string>('');
  const [error, setError] = useState('');

  useEffect(() => {
    document.title = result === '' ? 'Infinite Calc' : `${expression} = ${result.slice(0, 20)}`;
  }, [expression, result]);

  function run(compute: () => string) {
    try {
      setResult(compute());
      setError('');
    } catch (err: unknown) {
      setResult('');
      setError(err instanceof Error ? err.message : String(err));
    }
  }

  function handleSubmit(event: FormEvent) {
    event.preventDefault();
    run(() => evaluate(expression));
  }

  return (
    <main>
      <h1>Infinite Calc</h1>
      <form onSubmit={handleSubmit}>
        <label>
          Expression (+ - * / % ^ and parentheses)
          <input value={expression} onChange={(e) => setExpression(e.target.value)} placeholder="(2 + 3) * 4" />
        </label>
        <button type="submit">=</button>
        <button type="button" onClick={() => run(() => add(result || '0', '1'))}>
          Result + 1
        </button>
      </form>
      {result && <output>{result}</output>}
      {error && <p role="alert">{error}</p>}
    </main>
  );
}
