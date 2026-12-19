const byId = id => document.getElementById(id);
const form = byId('jobForm');
const operation = byId('operation');
const input = byId('input');
const result = byId('result');
const copyButton = byId('copy');

const formats = {
  Batch: ['JSON array of 1–100 jobs', `[
  {"type":"Reverse String","data":"Hello"},
  {"type":"Sort","data":[8,3,1]},
  {"type":"Simulate Delay","data":2000}
]`],
  'Reverse String': ['Text to reverse', 'Hello, world!'],
  Hash: ['Text for a noncryptographic hash', 'ThreadFoundry'],
  Compress: ['Text to compress into hexadecimal zlib data', 'Hello hello hello'],
  Sort: ['JSON array of numbers', '[8, 3, 1, 5]'],
  'Matrix Multiplication': ['JSON object with two matrices named a and b', '{"a":[[1,2],[3,4]],"b":[[5],[6]]}'],
  'Simulate Delay': ['Whole milliseconds from 0 to 60000', '2000']
};

function updateHint() {
  const [hint, example] = formats[operation.value];
  byId('action').textContent = operation.value === 'Batch' ? 'Dispatch batch' : 'Submit job';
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

async function track(jobId, update, type) {
  while (true) {
    const { status } = await request('/' + jobId + '/status');
    if (status === 'Completed' || status === 'Failed') {
      const response = await request('/' + jobId + '/result');
      update(status, response.result);
      return;
    }
    update(status, type + '…');
    await new Promise(resolve => setTimeout(resolve, 500));
  }
}

async function trackBatch(receipts, jobs) {
  const rows = receipts.map(({ jobId, error }, i) => ({
    label: (i + 1) + '. ' + jobs[i].type + (error ? '' : ' #' + jobId),
    state: error ? 'Failed' : 'Queued',
    output: error || ''
  }));
  function render() {
    const done = rows.filter(row => ['Completed', 'Failed'].includes(row.state)).length;
    const failed = rows.some(row => row.state === 'Failed');
    byId('jobId').textContent = done + ' / ' + rows.length + ' finished';
    show(done < rows.length ? 'Running' : failed ? 'Failed' : 'Completed',
      rows.map(row => row.label + ' · ' + row.state + (row.output ? '\n' + row.output : '')).join('\n\n'));
    copyButton.disabled = done < rows.length;
  }
  render();
  await Promise.all(receipts.map(async ({ jobId, error }, i) => {
    if (error) return;
    function update(state, output) {
      rows[i].state = state;
      rows[i].output = ['Completed', 'Failed'].includes(state) ? output : '';
      render();
    }
    try {
      await track(jobId, update, jobs[i].type);
    } catch (error) {
      update('Failed', error.message);
    }
  }));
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
    if (['Batch', 'Sort', 'Matrix Multiplication', 'Simulate Delay'].includes(type)) {
      try {
        data = JSON.parse(data);
      } catch {
        throw new Error('Invalid JSON. Select “Use example” to see the expected format.');
      }
    }
    const batch = type === 'Batch';
    const receipt = await request(batch ? '/batch' : '', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(batch ? data : { type, data })
    });
    if (batch) {
      await trackBatch(receipt, data);
    } else {
      byId('jobId').textContent = 'Job ID ' + receipt.jobId;
      await track(receipt.jobId, show, type);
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
