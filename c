<!DOCTYPE html>
<html lang="el" class="scroll-smooth">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Εργαλείο Υπολογισμού Δείκτη Ισότητας Φύλων</title>
    <script src="https://cdn.tailwindcss.com"></script>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <script src="https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0"></script>
    <link rel="preconnect" href="https://fonts.googleapis.com">
    <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700;800&display=swap" rel="stylesheet">
    <style>
        body { font-family: 'Inter', sans-serif; background-color: #f0f4f8; }
        .domain-card, .chart-card { background-color: white; border-radius: 0.75rem; box-shadow: 0 4px 6px -1px rgb(0 0 0 / 0.1), 0 2px 4px -2px rgb(0 0 0 / 0.1); transition: all 0.3s; }
        .result-card { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); color: white; }
        .result-item { background-color: rgba(255, 255, 255, 0.1); backdrop-filter: blur(10px); }
        .btn { transition: all 0.2s; }
        .btn:hover { transform: translateY(-2px); box-shadow: 0 10px 15px -3px rgb(0 0 0 / 0.1), 0 4px 6px -4px rgb(0 0 0 / 0.1); }
        input[type="number"] { -moz-appearance: textfield; }
        input[type="number"]::-webkit-inner-spin-button, input[type="number"]::-webkit-outer-spin-button { -webkit-appearance: none; margin: 0; }
        .indicator-input-group { display: grid; grid-template-columns: 1fr; gap: 0.75rem; }
        @media (min-width: 640px) { .indicator-input-group { grid-template-columns: 1fr 1fr; } }
        .formula-box { background-color: #f3f4f6; padding: 1rem; border-radius: 0.5rem; font-family: 'Courier New', Courier, monospace; font-size: 1.1rem; color: #1f2937; border-left: 4px solid #4f46e5; overflow-x: auto; }
        .progress-container { width: 100%; background-color: #e5e7eb; border-radius: 0.5rem; overflow: hidden; height: 1rem; margin-bottom: 1rem; }
        .progress-bar { height: 100%; background-color: #6366f1; width: 0%; transition: width 0.3s; }
    </style>
</head>
<body>
    <header class="bg-white/80 backdrop-blur-md shadow-sm sticky top-0 z-50">
        <nav class="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-3 flex justify-between items-center">
            <div class="text-xl font-extrabold text-indigo-600">GenderEquality<span class="text-gray-700">Tool</span> 🇬🇷</div>
            <div class="hidden md:flex items-center space-x-8">
                <a href="#tool" class="text-gray-600 hover:text-indigo-600 font-medium">Εργαλείο Υπολογισμού</a>
                <a href="#methodology" class="text-gray-600 hover:text-indigo-600 font-medium">Μεθοδολογία</a>
                <a href="#about" class="text-gray-600 hover:text-indigo-600 font-medium">Σχετικά</a>
            </div>
        </nav>
    </header>

    <section class="bg-indigo-50">
        <div class="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-20 text-center">
            <h1 class="text-4xl md:text-5xl font-extrabold text-gray-900">Υπολογισμός Δείκτη Ισότητας των Φύλων</h1>
            <p class="mt-4 text-lg md:text-xl text-gray-600 max-w-3xl mx-auto">Διαδραστικό εργαλείο βασισμένο στη μεθοδολογία EIGE.</p>
            <a href="#tool" class="mt-8 inline-block bg-indigo-600 text-white font-bold py-3 px-8 rounded-lg hover:bg-indigo-700 transform hover:scale-105">Ξεκινήστε</a>
        </div>
    </section>

    <main id="tool" class="py-16 max-w-7xl mx-auto px-4 sm:px-6 lg:px-8">
        <!-- Progress + Save/Load/Export -->
        <div class="mb-8 space-y-4">
            <div class="progress-container"><div id="form-progress-bar" class="progress-bar"></div></div>
            <div class="flex gap-4 justify-center">
                <button id="save-btn" class="btn bg-green-500 hover:bg-green-600 text-white py-2 px-4 rounded">Αποθήκευση</button>
                <button id="load-btn" class="btn bg-blue-500 hover:bg-blue-600 text-white py-2 px-4 rounded">Φόρτωση</button>
                <button id="export-json-btn" class="btn bg-yellow-500 hover:bg-yellow-600 text-white py-2 px-4 rounded">Export JSON</button>
                <button id="export-csv-btn" class="btn bg-yellow-700 hover:bg-yellow-800 text-white py-2 px-4 rounded">Export CSV</button>
            </div>
        </div>

        <form id="calculator-form" class="space-y-8"></form>
        <div id="error-message" class="hidden mt-6 text-center text-red-600 bg-red-100 p-3 rounded-lg font-semibold"></div>

        <div id="results-section" class="hidden mt-12">
            <h2 class="text-3xl font-bold text-center text-gray-800 mb-8">Αποτελέσματα</h2>
            <div class="result-card p-6 sm:p-8 rounded-xl shadow-lg mb-8 text-center">
                <h3 class="text-xl font-semibold opacity-80">Συνολικός Δείκτης Ισότητας Φύλων</h3>
                <p id="final-score" class="text-6xl font-bold mt-2">0.00</p>
            </div>
            <div class="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6"></div>
        </div>

        <div id="charts-section" class="hidden mt-12">
            <h2 class="text-3xl font-bold text-center text-gray-800 mb-8">Συγκριτική Ανάλυση ανά Τομέα</h2>
            <div id="charts-container" class="grid grid-cols-1 lg:grid-cols-2 gap-8"></div>
        </div>

        <div id="subdomain-charts-section" class="hidden mt-12">
            <h2 class="text-3xl font-bold text-center text-gray-800 mb-8">Συγκριτική Ανάλυση ανά Υποτομέα</h2>
            <div id="subdomain-charts-container" class="grid grid-cols-1 lg:grid-cols-2 gap-8"></div>
        </div>
    </main>

    <section id="methodology" class="py-16 bg-white">
        <div class="max-w-4xl mx-auto px-4 sm:px-6 lg:px-8 text-gray-700 space-y-8">
            <h2 class="text-3xl font-bold text-center text-gray-800 mb-12">Μεθοδολογία</h2>
            <!-- βήματα 1 έως 6 ... similar to your structure ... -->
        </div>
    </section>

    <section id="about" class="py-16 bg-gray-50">
        <div class="max-w-4xl mx-auto px-4 sm:px-6 lg:px-8 text-center text-gray-700 text-lg">
            <h2 class="text-3xl font-bold text-gray-800 mb-12">Σχετικά με το Εργαλείο</h2>
            <p>Πρακτικό εργαλείο για ερευνητές, φορείς, φοιτητές — με δυνατότητα προσομοίωσης με υποθετικά δεδομένα.</p>
        </div>
    </section>

    <footer class="bg-gray-800 text-white py-8 text-center">
        <p>&copy; 2025 Εργαλείο Υπολογισμού Δείκτη Ισότητας Φύλων. All rights reserved.</p>
        <p class="text-sm text-gray-400 mt-2">Πηγή: <a href="https://eige.europa.eu/" target="_blank" class="underline hover:text-indigo-400">EIGE</a></p>
    </footer>

    <script>
    document.addEventListener('DOMContentLoaded', () => {
        const BENCHMARKS = { fte:60.9, duration:41.2, segregation_work:27.7, flexibility:52.6,
            prospects:71.7, earnings:3492, income:33457, poverty:91.8, s80s20:0.3,
            graduates:36.8, participation_knowledge:39.0, segregation_knowledge:48.2,
            leisure:57.2, voluntary:35.5, health_self:82.8, health_life_exp:83.0,
            health_hly:73.9, health_risky:74.3, health_healthy:63.6, health_medical:99.7, health_dental:99.3 };
        const DOMAIN_WEIGHTS = { work:0.193293420026752, money:0.154066793988684,
            knowledge:0.216676323111808, time:0.145891003769590, power:0.190954414426013, health:0.099118044677153 };
        const COMPARISON_DATA = {
            eu: { work:74.2, money:83.4, knowledge:64.2, time:68.5, power:61.4, health:88.6 },
            el: { work:69.4, money:73.5, knowledge:57.7, time:67.1, power:33.2, health:85.2 }
        };
        const COMPARISON_DATA_SUBDOMAINS = {
            eu:{ work_participation:83.3, work_segregation_quality:66.1,
                money_financial:78.0, money_situation:89.2,
                knowledge_attainment:75.5, knowledge_segregation:54.5,
                time_care:78.7, time_social:59.7,
                power_political:62.6, power_economic:57.6, power_social:64.0,
                health_status:91.5, health_behaviour:77.8, health_access:97.6 },
            el:{ work_participation:74.9, work_segregation_quality:64.3,
                money_financial:62.1, money_situation:86.9,
                knowledge_attainment:71.1, knowledge_segregation:46.7,
                time_care:74.8, time_social:60.2,
                power_political:37.7, power_economic:37.4, power_social:26.0,
                health_status:94.6, health_behaviour:71.0, health_access:92.1 }
        };
        const INDICATORS_CONFIG = [ /*... όλη η δομή όπως προηγουμένως ...*/ ];

        const form = document.getElementById('calculator-form');
        INDICATORS_CONFIG.forEach(domain => {
            const domainCard = document.createElement('div');
            domainCard.className = 'domain-card p-6';
            domainCard.innerHTML = `<h2 class="text-2xl font-bold text-indigo-700 mb-6 border-b-2 border-indigo-200 pb-3">${domain.name}</h2>`;
            const subdomainsContainer = document.createElement('div');
            subdomainsContainer.className = 'space-y-6';
            domain.subdomains.forEach(sub => {
                const subEl = document.createElement('div');
                subEl.innerHTML = `<h3 class="text-xl font-semibold text-gray-700 mb-4">${sub.name}</h3>`;
                const indicatorsGrid = document.createElement('div');
                indicatorsGrid.className = 'space-y-4';
                sub.indicators.forEach(ind => {
                    const html = `
                    <div class="indicator-item">
                        <label class="block text-md font-medium text-gray-600 mb-2">${ind.name}</label>
                        <div class="indicator-input-group">
                            <div>
                                <div class="relative rounded-md shadow-sm">
                                    <div class="pointer-events-none absolute inset-y-0 left-0 flex items-center pl-3">
                                        <span class="text-gray-500 sm:text-sm">Γ</span>
                                    </div>
                                    <input type="number" step="0.1" id="${ind.id}-w" class="block w-full rounded-md border-gray-300 pl-7 pr-3 focus:border-indigo-500 focus:ring-indigo-500 sm:text-sm" placeholder="Γυναίκες">
                                </div>
                            </div>
                            <div>
                                <div class="relative rounded-md shadow-sm">
                                    <div class="pointer-events-none absolute inset-y-0 left-0 flex items-center pl-3">
                                        <span class="text-gray-500 sm:text-sm">Α</span>
                                    </div>
                                    <input type="number" step="0.1" id="${ind.id}-m" class="block w-full rounded-md border-gray-300 pl-7 pr-3 focus:border-indigo-500 focus:ring-indigo-500 sm:text-sm" placeholder="Άνδρες">
                                </div>
                            </div>
                        </div>
                    </div>`;
                    indicatorsGrid.innerHTML += html;
                });
                subEl.appendChild(indicatorsGrid);
                subdomainsContainer.appendChild(subEl);
            });
            domainCard.appendChild(subdomainsContainer);
            form.appendChild(domainCard);
        });

        let indicatorInputs = {};
        INDICATORS_CONFIG.forEach(d => d.subdomains.forEach(sd =>
            sd.indicators.forEach(ind => {
                const wInput = document.getElementById(`${ind.id}-w`);
                const mInput = document.getElementById(`${ind.id}-m`);
                indicatorInputs[ind.id] = { wInput, mInput };
                [wInput, mInput].forEach(inp =>
                    inp.addEventListener('input', () => {
                        inp.classList.remove('border-red-500');
                        if (inp.nextElementSibling?.className?.includes('text-red-600')) inp.nextElementSibling.remove();
                        updateProgressBar();
                    })
                );
            })
        ));

        function updateProgressBar() {
            const total = Object.values(indicatorInputs).length * 2, valid = Object.values(indicatorInputs).reduce((acc, {wInput, mInput}) => {
                const isValid = val => val.trim() !== '' && !isNaN(val) && parseFloat(val) >= 0;
                return acc + (isValid(wInput.value)?1:0) + (isValid(mInput.value)?1:0);
            }, 0);
            document.getElementById('form-progress-bar').style.width = `${Math.round(valid / total * 100)}%`;
        }

        function saveToLocalStorage() {
            const data = Object.entries(indicatorInputs).reduce((acc, [id, {wInput, mInput}]) => {
                acc[id] = { w: wInput.value, m: mInput.value };
                return acc;
            }, {});
            localStorage.setItem('genderEqualityData', JSON.stringify(data));
            alert('Δεδομένα αποθηκεύτηκαν τοπικά.');
        }
        function loadFromLocalStorage() {
            const raw = localStorage.getItem('genderEqualityData');
            if (!raw) return alert('Δεν βρέθηκαν αποθηκευμένα δεδομένα.');
            try {
                const dt = JSON.parse(raw);
                Object.entries(dt).forEach(([id, {w, m}]) => {
                    if (indicatorInputs[id]) {
                        indicatorInputs[id].wInput.value = w;
                        indicatorInputs[id].mInput.value = m;
                    }
                });
                updateProgressBar();
                alert('Δεδομένα φορτώθηκαν.');
            } catch (er) {
                console.error(er);
                alert('Σφάλμα κατά την ανάκτηση δεδομένων.');
            }
        }
        function downloadBlob(blob, filename) {
            const url = URL.createObjectURL(blob), a = document.createElement('a');
            a.href = url; a.download = filename; a.click();
            URL.revokeObjectURL(url);
        }
        function exportJSON() {
            const raw = localStorage.getItem('genderEqualityData');
            if (!raw) return alert('Δεν υπάρχουν δεδομένα για εξαγωγή.');
            downloadBlob(new Blob([raw], { type: 'application/json' }), 'data.json');
        }
        function exportCSV() {
            const rows = [['Indicator','Women','Men'], ...Object.entries(indicatorInputs).map(([id,{wInput,mInput}]) => [id, wInput.value, mInput.value])];
            const csv = rows.map(r => r.map(v => `"${v}"`).join(',')).join('\n');
            downloadBlob(new Blob([csv], { type: 'text/csv' }), 'data.csv');
        }
        document.getElementById('save-btn').addEventListener('click', saveToLocalStorage);
        document.getElementById('load-btn').addEventListener('click', loadFromLocalStorage);
        document.getElementById('export-json-btn').addEventListener('click', exportJSON);
        document.getElementById('export-csv-btn').addEventListener('click', exportCSV);

        const originalCalc = calculateAndShowResults;
        window.calculateAndShowResults = function() {
            try {
                originalCalc();
            } catch(err) {
                console.error(err);
                alert('Σφάλμα κατά τον υπολογισμό. Έλεγξε τα πεδία.');
            }
            Object.values(indicatorInputs).forEach(({wInput, mInput}) => {
                [wInput, mInput].forEach(inp => {
                    if (inp.value.trim() === '' || isNaN(parseFloat(inp.value)) || parseFloat(inp.value) < 0) {
                        if (!inp.nextElementSibling || !inp.nextElementSibling.className.includes('text-red-600')) {
                            const span = document.createElement('span');
                            span.textContent = 'Μη αποδεκτή τιμή';
                            span.className = 'text-red-600 text-sm';
                            inp.after(span);
                        }
                    }
                });
            });
            updateProgressBar();
        };

        updateProgressBar();
    });
    </script>
</body>
</html>
