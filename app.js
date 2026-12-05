const state = {
  queue: [
    { id: 1001, name: 'Asha Rao', age: 35, symptoms: 'Chest pain', priority: 1 },
    { id: 1002, name: 'Kabir Shah', age: 52, symptoms: 'High fever', priority: 2 },
    { id: 1003, name: 'Meera Das', age: 29, symptoms: 'Minor fracture', priority: 3 },
    { id: 1004, name: 'Rohan Iyer', age: 67, symptoms: 'Mild headache', priority: 4 }
  ],
  history: [],
  nextId: 1005,
  totalRegistered: 4
};

const levelNames = { 1: 'Critical', 2: 'High', 3: 'Medium', 4: 'Low' };

function escapeHtml(value) {
  return String(value)
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#039;');
}

function showToast(message) {
  const toast = document.getElementById('toast');
  toast.textContent = message;
  toast.classList.add('show');
  window.clearTimeout(showToast.timer);
  showToast.timer = window.setTimeout(() => toast.classList.remove('show'), 2600);
}

function insertInEmergencyOrder(patient) {
  let index = state.queue.findIndex(item => patient.priority < item.priority);
  if (index === -1) {
    index = state.queue.length;
  } else {
    while (index < state.queue.length && state.queue[index].priority === patient.priority) {
      index++;
    }
  }
  state.queue.splice(index, 0, patient);
}

function getCounts() {
  const counts = { 1: 0, 2: 0, 3: 0, 4: 0 };
  state.queue.forEach(patient => counts[patient.priority]++);
  return counts;
}

function levelBadge(priority) {
  return `<span class="level-badge level-${priority}">${levelNames[priority]}</span>`;
}

function renderDashboardStats() {
  const counts = getCounts();
  const cards = [
    { icon: 'P', value: state.totalRegistered, label: 'Total Registered Patients', className: '' },
    { icon: 'W', value: state.queue.length, label: 'Currently Waiting', className: '' },
    { icon: 'T', value: state.history.length, label: 'Patients Treated', className: '' },
    { icon: 'C', value: counts[1], label: 'Critical Cases', className: 'critical' }
  ];
  document.getElementById('dashboardStats').innerHTML = cards.map(card => `
    <article class="stat-card ${card.className}"><span class="stat-icon">${card.icon}</span><div><strong>${card.value}</strong><span>${card.label}</span></div></article>`).join('');
}

function renderDashboardQueue() {
  const body = document.getElementById('dashboardQueue');
  const patients = state.queue.slice(0, 5);
  if (!patients.length) {
    body.innerHTML = '<tr class="empty-row"><td colspan="4">No patients are currently waiting.</td></tr>';
    return;
  }
  body.innerHTML = patients.map(patient => `
    <tr><td><strong>${patient.id}</strong></td><td>${escapeHtml(patient.name)}</td><td>${levelBadge(patient.priority)}</td><td><span class="status-badge">Waiting</span></td></tr>`).join('');
}

function renderDepartmentOverview() {
  const counts = getCounts();
  const max = Math.max(...Object.values(counts), 1);
  const levels = [
    ['Critical', counts[1]], ['High', counts[2]], ['Medium', counts[3]], ['Low', counts[4]]
  ];
  document.getElementById('departmentOverview').innerHTML = levels.map(([label, count]) => `
    <div class="distribution-row"><span>${label}</span><div class="distribution-track"><i style="width:${count / max * 100}%"></i></div><strong>${count}</strong></div>`).join('');
}

function renderRecentActivity() {
  const recent = state.history.slice(0, 3);
  const container = document.getElementById('recentActivity');
  if (!recent.length) {
    container.innerHTML = '<div class="empty-row" style="grid-column:1/-1;padding:42px 16px;text-align:center;color:var(--muted)">No treatment activity yet.</div>';
    return;
  }
  container.innerHTML = recent.map(patient => {
    const initials = patient.name.split(' ').map(word => word[0]).join('').slice(0, 2).toUpperCase();
    return `<div class="recent-item"><span class="recent-avatar">${initials}</span><div><strong>${escapeHtml(patient.name)}</strong><span>ID ${patient.id} · Treated</span></div></div>`;
  }).join('');
}

function renderWaitingTable() {
  const searchText = document.getElementById('waitingSearch').value.trim().toLowerCase();
  const levelFilter = document.getElementById('levelFilter').value;
  let patients = state.queue.filter(patient => {
    const matchesText = !searchText || String(patient.id).includes(searchText) || patient.name.toLowerCase().includes(searchText);
    const matchesLevel = levelFilter === 'all' || String(patient.priority) === levelFilter;
    return matchesText && matchesLevel;
  });

  document.getElementById('waitingTotal').textContent = state.queue.length;
  const body = document.getElementById('waitingTable');
  if (!patients.length) {
    body.innerHTML = '<tr class="empty-row"><td colspan="7"><strong>No waiting patients found</strong><br><span>Change the filter or register a new patient.</span></td></tr>';
    return;
  }
  body.innerHTML = patients.map(patient => `
    <tr>
      <td><strong>${patient.id}</strong></td>
      <td>${escapeHtml(patient.name)}</td>
      <td>${patient.age}</td>
      <td>${escapeHtml(patient.symptoms)}</td>
      <td>${levelBadge(patient.priority)}</td>
      <td><span class="status-badge">Waiting</span></td>
      <td><button class="cancel-button" type="button" data-cancel-id="${patient.id}">Cancel</button></td>
    </tr>`).join('');
}

function renderHistory() {
  const body = document.getElementById('historyTable');
  if (!state.history.length) {
    body.innerHTML = '<tr><td colspan="6"><div class="history-empty">No treated patients have been recorded.</div></td></tr>';
    return;
  }
  body.innerHTML = state.history.map((patient, index) => `
    <tr>
      <td><strong>${patient.id}</strong></td>
      <td>${escapeHtml(patient.name)}</td>
      <td>${patient.age}</td>
      <td>${levelBadge(patient.priority)}</td>
      <td><span class="status-badge status-treated">Treated</span></td>
      <td><span class="treatment-order">${index + 1}</span></td>
    </tr>`).join('');
}

function renderStatistics() {
  const counts = getCounts();
  const cards = [
    { icon: 'P', value: state.totalRegistered, label: 'Total Registered Patients' },
    { icon: 'W', value: state.queue.length, label: 'Currently Waiting' },
    { icon: 'T', value: state.history.length, label: 'Total Treated' },
    { icon: 'C', value: counts[1], label: 'Critical Patients', className: 'critical' },
    { icon: 'H', value: counts[2], label: 'High-Priority Patients' },
    { icon: 'M', value: counts[3], label: 'Medium-Priority Patients' },
    { icon: 'L', value: counts[4], label: 'Low-Priority Patients' }
  ];
  document.getElementById('statisticsCards').innerHTML = cards.map(card => `
    <article class="stat-card ${card.className || ''}"><span class="stat-icon">${card.icon}</span><div><strong>${card.value}</strong><span>${card.label}</span></div></article>`).join('');

  const max = Math.max(...Object.values(counts), 1);
  const levels = [['Critical', counts[1]], ['High', counts[2]], ['Medium', counts[3]], ['Low', counts[4]]];
  document.getElementById('levelDistribution').innerHTML = levels.map(([label, count]) => `
    <div class="bar-row"><span>${label}</span><div class="bar-track"><i style="width:${count / max * 100}%"></i></div><strong>${count}</strong></div>`).join('');

  document.getElementById('statusDistribution').innerHTML = `
    <div><strong>${state.queue.length}</strong><span>Waiting</span></div>
    <div><strong>${state.history.length}</strong><span>Treated</span></div>`;
}

function refreshAll() {
  document.getElementById('generatedId').textContent = `Patient ID ${state.nextId}`;
  document.getElementById('notificationDot').hidden = state.queue.length === 0;
  renderDashboardStats();
  renderDashboardQueue();
  renderDepartmentOverview();
  renderRecentActivity();
  renderWaitingTable();
  renderHistory();
  renderStatistics();
}

const viewTitles = {
  dashboard: 'Dashboard', register: 'Register Patient', waiting: 'Waiting Patients',
  search: 'Patient Search', history: 'Treatment History', statistics: 'Statistics', about: 'About'
};

function openView(viewName) {
  document.querySelectorAll('.app-view').forEach(view => view.classList.remove('active'));
  document.querySelectorAll('.nav-item').forEach(item => item.classList.toggle('active', item.dataset.view === viewName));
  const view = document.getElementById(`view-${viewName}`);
  if (view) view.classList.add('active');
  document.getElementById('pageTitle').textContent = viewTitles[viewName] || 'Dashboard';
  closeSidebar();
  window.scrollTo({ top: 0, behavior: 'smooth' });
  refreshAll();
}

function closeSidebar() {
  document.getElementById('sidebar').classList.remove('open');
  document.getElementById('sidebarOverlay').classList.remove('open');
  document.getElementById('menuToggle').setAttribute('aria-expanded', 'false');
}

document.querySelectorAll('.nav-item').forEach(item => item.addEventListener('click', () => openView(item.dataset.view)));
document.querySelectorAll('[data-go]').forEach(button => button.addEventListener('click', () => openView(button.dataset.go)));

const menuToggle = document.getElementById('menuToggle');
menuToggle.addEventListener('click', () => {
  const open = document.getElementById('sidebar').classList.toggle('open');
  document.getElementById('sidebarOverlay').classList.toggle('open', open);
  menuToggle.setAttribute('aria-expanded', String(open));
});
document.getElementById('sidebarOverlay').addEventListener('click', closeSidebar);

document.getElementById('patientForm').addEventListener('submit', event => {
  event.preventDefault();
  const form = event.currentTarget;
  const formData = new FormData(form);
  const name = formData.get('name').trim();
  const age = Number(formData.get('age'));
  const symptoms = formData.get('symptoms').trim();
  const priority = Number(formData.get('priority'));
  const message = document.getElementById('registerMessage');

  if (!name || !age && age !== 0 || !symptoms || !priority) {
    message.textContent = 'Please complete every required field and select an emergency level.';
    message.classList.add('error');
    return;
  }
  if (age < 0 || age > 120) {
    message.textContent = 'Please enter an age between 0 and 120.';
    message.classList.add('error');
    return;
  }

  const patient = { id: state.nextId++, name, age, symptoms, priority };
  state.totalRegistered++;
  insertInEmergencyOrder(patient);
  form.reset();
  message.textContent = `Patient ${patient.id} was registered successfully.`;
  message.classList.remove('error');
  refreshAll();
  showToast(`Patient ${patient.id} added to the waiting list`);
});

document.getElementById('clearFormBtn').addEventListener('click', () => {
  document.getElementById('patientForm').reset();
  const message = document.getElementById('registerMessage');
  message.textContent = '';
  message.classList.remove('error');
});

document.getElementById('waitingSearch').addEventListener('input', renderWaitingTable);
document.getElementById('levelFilter').addEventListener('change', renderWaitingTable);
document.getElementById('refreshWaitingBtn').addEventListener('click', () => {
  renderWaitingTable();
  showToast('Waiting list refreshed');
});

document.getElementById('waitingTable').addEventListener('click', event => {
  const button = event.target.closest('[data-cancel-id]');
  if (!button) return;
  const id = Number(button.dataset.cancelId);
  const index = state.queue.findIndex(patient => patient.id === id);
  if (index === -1) return;
  const removed = state.queue[index];
  state.queue.splice(index, 1);
  refreshAll();
  showToast(`Registration for patient ${removed.id} cancelled`);
});

function treatNextPatient() {
  if (!state.queue.length) {
    showToast('No patients are currently waiting');
    return;
  }
  const patient = state.queue.shift();
  state.history.unshift(patient);
  refreshAll();
  showToast(`Patient ${patient.id} moved to treated status`);
}
document.getElementById('treatNextBtn').addEventListener('click', treatNextPatient);

document.getElementById('patientSearchBtn').addEventListener('click', searchPatient);
document.getElementById('patientSearchId').addEventListener('keydown', event => {
  if (event.key === 'Enter') searchPatient();
});

function searchPatient() {
  const id = Number(document.getElementById('patientSearchId').value);
  const waiting = state.queue.find(patient => patient.id === id);
  const treated = state.history.find(patient => patient.id === id);
  const patient = waiting || treated;
  const container = document.getElementById('searchResult');
  if (!patient) {
    container.innerHTML = '<div class="empty-search"><span>S</span><h3>No patient found</h3><p>Check the patient ID and try again.</p></div>';
    return;
  }
  container.innerHTML = `
    <div class="result-details">
      <div class="result-status"><h3>Patient Record</h3><span>${waiting ? 'Waiting' : 'Treated'}</span></div>
      <div class="result-grid">
        <div class="result-field"><span>Patient ID</span><strong>${patient.id}</strong></div>
        <div class="result-field"><span>Patient Name</span><strong>${escapeHtml(patient.name)}</strong></div>
        <div class="result-field"><span>Age</span><strong>${patient.age}</strong></div>
        <div class="result-field"><span>Emergency Level</span><strong>${levelNames[patient.priority]}</strong></div>
        <div class="result-field span-two"><span>Symptoms</span><strong>${escapeHtml(patient.symptoms)}</strong></div>
        <div class="result-field span-two"><span>Current Status</span><strong>${waiting ? 'Currently Waiting' : 'Treatment Completed'}</strong></div>
      </div>
    </div>`;
}

const date = new Intl.DateTimeFormat('en', { weekday: 'short', day: 'numeric', month: 'long', year: 'numeric' });
document.getElementById('headerDate').textContent = date.format(new Date());

refreshAll();
