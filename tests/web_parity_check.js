const fs = require('fs');
const path = require('path');
const vm = require('vm');

const stubElement = {
  value: '',
  textContent: '',
  className: '',
  innerHTML: '',
  addEventListener: () => {},
  style: {}
};
const sandbox = {
  module: { exports: {} },
  console,
  document: {
    addEventListener: () => {},
    getElementById: () => stubElement,
    createElement: () => ({ click: () => {}, href: '', download: '' })
  },
  Blob: function () {},
  URL: { createObjectURL: () => '', revokeObjectURL: () => {} }
};
vm.createContext(sandbox);
vm.runInContext(fs.readFileSync(path.resolve('web/app.js'), 'utf8'), sandbox);
const app = sandbox.module.exports;

const expected = [
  { kode: 'K04-001', m1: 41.771648, m2: 44.853634, s: 43.312641 },
  { kode: 'K04-015', m1: 14.277963, m2: 86.234259, s: 50.256111 },
  { kode: 'K04-022', m1: 91.898827, m2: 34.188341, s: 63.043584 },
  { kode: 'K04-029', m1: 61.381456, m2: 37.129390, s: 49.255423 },
  { kode: 'K04-030', m1: 61.381456, m2: 37.129390, s: 49.255423 }
];
const expectedRank = ['K04-023', 'K04-014', 'K04-022', 'K04-004', 'K04-020'];
const tolerance = 1e-6;

function near(a, b) {
  return Math.abs(a - b) <= tolerance;
}

function fixed6(v) {
  return Number(v).toFixed(6);
}

const records = app.loadInitialData();
let failures = 0;

if (app.DATASET.length !== 30) {
  console.log('DATASET_FAIL=' + app.DATASET.length);
  failures++;
}

const result = app.calculateAll(records);
if (!result.ok) {
  console.log('CALC_FAIL=' + result.error);
  process.exit(1);
}

for (const item of expected) {
  const found = records.find(r => r.kode === item.kode);
  if (!found) {
    console.log('VEC ' + item.kode + ' NOT_FOUND');
    failures++;
    continue;
  }
  console.log('VEC ' + item.kode + ' M1=' + fixed6(found.m1) + ' M2=' + fixed6(found.m2) + ' S=' + fixed6(found.s));
  if (!(near(found.m1, item.m1) && near(found.m2, item.m2) && near(found.s, item.s))) {
    failures++;
  }
}

const ranked = app.selectionSort(records.filter(r => r.status === 'VALID'), 'skor_akhir');
for (let i = 0; i < expectedRank.length; i++) {
  console.log('RANK ' + (i + 1) + ' ' + ranked[i].kode + ' S=' + fixed6(ranked[i].s));
  if (ranked[i].kode !== expectedRank[i]) failures++;
}

const bad = {
  kode: 'K04-901', wilayah: 'Wilayah Fiktif 901', skenario: 'Perkotaan Fiktif',
  volume: 0, kualitas: 150, kontinuitas: 0, kebutuhan: 0, jarak: 0,
  defisit: NaN, status: '', alasanStatus: ''
};
app.validateCandidate(bad);
console.log('INVALID_CASE ' + bad.status);
if (bad.status !== 'INVALID' || !bad.alasanStatus.includes('kualitas')) failures++;

const incomplete = {
  kode: 'K04-902', wilayah: 'Wilayah Fiktif 902', skenario: 'Perkotaan Fiktif',
  volume: NaN, kualitas: 80, kontinuitas: 10, kebutuhan: 100, jarak: 1,
  defisit: NaN, status: '', alasanStatus: ''
};
app.validateCandidate(incomplete);
console.log('INCOMPLETE_CASE ' + incomplete.status);
if (incomplete.status !== 'DATA_INCOMPLETE' || !incomplete.alasanStatus.includes('volume')) failures++;

console.log('OVERALL ' + (failures === 0 ? 'PASS' : 'FAIL'));
process.exit(failures === 0 ? 0 : 1);
