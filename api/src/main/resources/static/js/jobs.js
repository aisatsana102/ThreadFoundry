const byId = id => document.getElementById(id);
const form = byId('jobForm');
const operation = byId('operation');
const input = byId('input');
const result = byId('result');
const copyButton = byId('copy');

const formats = {
  'Reverse String': ['Text to reverse', 'Hello, world!'],
  Hash: ['Text for a noncryptographic hash', 'ThreadGulag'],
  Compress: ['Text to compress into hexadecimal zlib data', 'Hello hello hello'],
  Sort: ['JSON array of numbers', '[8, 3, 1, 5]'],
  'Matrix Multiplication': ['JSON object with two matrices named a and b', '{"a":[[1,2],[3,4]],"b":[[5],[6]]}'],
  'Simulate Delay': ['Whole milliseconds from 0 to 60000', '2000']
};

function updateHint() {
  const [hint, example] = formats[operation.value];
  byId('hint').textContent = hint;
  input.placeholder = hint.startsWith('Text') ? 'Enter text here…' : example;
}
operation.onchange = updateHint;
updateHint();
byId('example').onclick = () => {
  input.value = formats[operation.value][1];
  input.focus();
};

function show(state, text) {
  byId('status').textContent = state;
  byId('status').dataset.state = state;
  byId('empty').hidden = true;
  result.hidden = false;
  result.textContent = text;
  copyButton.disabled = state !== 'Completed';
}

async function request(path, options) {
  const response = await fetch(form.dataset.url + path, { cache: 'no-store', ...options });
  const body = await response.json();
  if (!response.ok) throw new Error(body.message || 'Request failed.');
  return body;
}

form.onsubmit = async event => {
  event.preventDefault();
  const type = operation.value;
  byId('jobId').textContent = 'Job ID —';
  copyButton.textContent = 'Copy result';
  byId('submit').disabled = true;
  show('Submitting', 'Submitting job…');
  try {
    let data = input.value;
    if (['Sort', 'Matrix Multiplication', 'Simulate Delay'].includes(type)) {
      try {
        data = JSON.parse(data);
      } catch {
        throw new Error('Invalid JSON. Select “Use example” to see the expected format.');
      }
    }
    const { jobId } = await request('', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ type, data })
    });
    byId('jobId').textContent = 'Job ID ' + jobId;
    while (true) {
      const { status } = await request('/' + jobId + '/status');
      if (status === 'Completed' || status === 'Failed') {
        const response = await request('/' + jobId + '/result');
        show(status, response.result);
        break;
      }
      show(status, type + '…');
      await new Promise(resolve => setTimeout(resolve, 500));
    }
  } catch (error) {
    show('Failed', error.message);
  } finally {
    byId('submit').disabled = false;
  }
};

copyButton.onclick = async () => {
  try {
    await navigator.clipboard.writeText(result.textContent);
    copyButton.textContent = 'Copied';
  } catch {
    copyButton.textContent = 'Copy unavailable';
  }
};
