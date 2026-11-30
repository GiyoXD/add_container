document.addEventListener('DOMContentLoaded', () => {
    // =========================================================================
    // Inline SVG Icons (Zero external font/CDN dependencies)
    // =========================================================================
    const ICONS = {
        refresh: '<svg class="icon" viewBox="0 0 24 24"><path d="M21 12a9 9 0 1 1-2.64-6.36"/><polyline points="21 3 21 9 15 9"/></svg>',
        spinner: '<svg class="icon spin" viewBox="0 0 24 24"><path d="M21 12a9 9 0 1 1-6.219-8.56"/></svg>',
        lock: '<svg class="icon" viewBox="0 0 24 24"><rect x="5" y="11" width="14" height="10" rx="2.5"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/></svg>',
        edit: '<svg class="icon" viewBox="0 0 24 24"><path d="M16.5 3.5L20.5 7.5L8.5 19.5L4 20.5L5 16Z"/><line x1="13.5" y1="6.5" x2="17.5" y2="10.5"/></svg>',
        sun: '<svg class="icon" viewBox="0 0 24 24"><circle cx="12" cy="12" r="4.2"/><line x1="12" y1="2.2" x2="12" y2="4.8"/><line x1="12" y1="19.2" x2="12" y2="21.8"/><line x1="2.2" y1="12" x2="4.8" y2="12"/><line x1="19.2" y1="12" x2="21.8" y2="12"/><line x1="5.07" y1="5.07" x2="6.91" y2="6.91"/><line x1="17.09" y1="17.09" x2="18.93" y2="18.93"/><line x1="5.07" y1="18.93" x2="6.91" y2="17.09"/><line x1="17.09" y1="6.91" x2="18.93" y2="5.07"/></svg>',
        moon: '<svg class="icon" viewBox="0 0 24 24"><path d="M21 12.79A9 9 0 1 1 11.21 3 7 7 0 0 0 21 12.79Z"/></svg>',
        trash: '<svg class="icon" viewBox="0 0 24 24"><path d="M3 6h18M8 6V4h8v2M6 6l1 14h10l1-14M10 10v6M14 10v6"/></svg>',
        arrowUp: '<svg class="icon" viewBox="0 0 24 24"><line x1="12" y1="19" x2="12" y2="5"/><polyline points="5 12 12 5 19 12"/></svg>',
        arrowDown: '<svg class="icon" viewBox="0 0 24 24"><line x1="12" y1="5" x2="12" y2="19"/><polyline points="19 12 12 19 5 12"/></svg>',
        chevronUp: '<svg class="icon" viewBox="0 0 24 24"><polyline points="6.5 14.5 12 9 17.5 14.5"/></svg>',
        chevronDown: '<svg class="icon" viewBox="0 0 24 24"><polyline points="6.5 9.5 12 15 17.5 9.5"/></svg>',
        inbox: '<svg class="icon" viewBox="0 0 24 24"><polyline points="22 12 16 12 14 15 10 15 8 12 2 12"/><path d="M5.45 5.11 2 12v6a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-6l-3.45-6.89A2 2 0 0 0 16.76 4H7.24a2 2 0 0 0-1.79 1.11z"/></svg>',
        bolt: '<svg class="icon" viewBox="0 0 24 24"><polygon points="13 2 3 14 12 14 11 22 21 10 12 10 13 2"/></svg>'
    };

    // =========================================================================
    // DOM Elements
    // =========================================================================
    const geminiKeyInput = document.getElementById('geminiKey');
    const geminiModelInput = document.getElementById('geminiModel');
    const spreadsheetIdInput = document.getElementById('spreadsheetId');
    const serviceAccountInput = document.getElementById('serviceAccountJson');

    const settingsContainer = document.getElementById('settingsContainer');
    const toggleSettingsBtn = document.getElementById('toggleSettings');
    const closeSettingsBtn = document.getElementById('closeSettingsBtn');
    const saveSettingsBtn = document.getElementById('saveSettings');
    const clearSettingsBtn = document.getElementById('clearSettings');

    const aiEntryCard = document.getElementById('aiEntryCard');
    const toggleAiEntryBtn = document.getElementById('toggleAiEntryBtn');
    const imageInput = document.getElementById('imageInput');
    const dropZone = document.getElementById('dropZone');
    const imagePreview = document.getElementById('imagePreview');
    const fileNameDisplay = document.getElementById('fileNameDisplay');
    const imagePathInput = document.getElementById('imagePathInput');
    const toggleUrlInput = document.getElementById('toggleUrlInput');
    const urlInputContainer = document.getElementById('urlInputContainer');
    const invoiceIdsInput = document.getElementById('invoiceIds');
    const processBtn = document.getElementById('processBtn');

    const logCard = document.getElementById('logCard');
    const toggleLogBtn = document.getElementById('toggleLogBtn');
    const clearLogBtn = document.getElementById('clearLogBtn');
    const logContainer = document.getElementById('log');

    const editModeToggleBtn = document.getElementById('editModeToggleBtn');
    const editModeIconSlot = document.getElementById('editModeIconSlot');
    const editModeLabel = document.getElementById('editModeLabel');
    const themeToggleBtn = document.getElementById('themeToggleBtn');
    const themeIconSlot = document.getElementById('themeIconSlot');
    const shortcutsBtn = document.getElementById('shortcutsBtn');

    // KPI Cards
    const kpiTotalCard = document.getElementById('kpiTotalCard');
    const kpiTotalCount = document.getElementById('kpiTotalCount');
    const kpiRedCard = document.getElementById('kpiRedCard');
    const kpiRedCount = document.getElementById('kpiRedCount');
    const kpiRedChevron = document.getElementById('kpiRedChevron');
    const kpiUndecidedCard = document.getElementById('kpiUndecidedCard');
    const kpiUndecidedCount = document.getElementById('kpiUndecidedCount');
    const kpiUndecidedChevron = document.getElementById('kpiUndecidedChevron');
    const kpiTodayCard = document.getElementById('kpiTodayCard');
    const kpiTodayCount = document.getElementById('kpiTodayCount');
    const kpiTodayChevron = document.getElementById('kpiTodayChevron');

    // Alert Drawers
    const alertDrawerRed = document.getElementById('alertDrawerRed');
    const redDrawerLabel = document.getElementById('redDrawerLabel');
    const closeRedDrawerBtn = document.getElementById('closeRedDrawerBtn');
    const redInvoiceBadges = document.getElementById('redInvoiceBadges');

    const alertDrawerAmber = document.getElementById('alertDrawerAmber');
    const undecidedDrawerLabel = document.getElementById('undecidedDrawerLabel');
    const closeAmberDrawerBtn = document.getElementById('closeAmberDrawerBtn');
    const undecidedInvoiceBadges = document.getElementById('undecidedInvoiceBadges');

    const alertDrawerGreen = document.getElementById('alertDrawerGreen');
    const todayDrawerLabel = document.getElementById('todayDrawerLabel');
    const closeGreenDrawerBtn = document.getElementById('closeGreenDrawerBtn');
    const greenInvoiceBadges = document.getElementById('greenInvoiceBadges');

    // Table & Toolbar
    const searchInput = document.getElementById('searchInput');
    const clearSearchInputBtn = document.getElementById('clearSearchInput');
    const rowCountPill = document.getElementById('rowCountPill');
    const fetchBtn = document.getElementById('fetchBtn');
    const fetchBtnIconSlot = document.getElementById('fetchBtnIconSlot');
    const fetchBtnText = document.getElementById('fetchBtnText');
    const tableCard = document.getElementById('tableCard');
    const tableHeader = document.getElementById('tableHeader');
    const tableBody = document.getElementById('tableBody');

    // Cross Date Picker Modal
    const crossDateModal = document.getElementById('crossDateModal');
    const crossModalTitle = document.getElementById('crossModalTitle');
    const crossModalSubtitle = document.getElementById('crossModalSubtitle');
    const crossDateInput = document.getElementById('crossDateInput');
    const crossDatePreview = document.getElementById('crossDatePreview');
    const quickYesterdayBtn = document.getElementById('quickYesterday');
    const quickTodayBtn = document.getElementById('quickToday');
    const quickTomorrowBtn = document.getElementById('quickTomorrow');
    const crossCancelBtn = document.getElementById('crossCancelBtn');
    const crossConfirmBtn = document.getElementById('crossConfirmBtn');

    // Shortcuts Modal
    const shortcutsModal = document.getElementById('shortcutsModal');
    const closeShortcutsBtn = document.getElementById('closeShortcutsBtn');

    // Bottom Status Bar
    const offlineBadge = document.getElementById('offlineBadge');
    const statusMessageLabel = document.getElementById('statusMessageLabel');

    // =========================================================================
    // Multi-Sheet Tabs Configuration
    // =========================================================================
    const TABS_CONFIG = [
        {
            id: '2026',
            sheetName: '2026',
            tabTitle: '2026',
            cacheKey: 'cached_sheet_data_2026',
            fetchRange: '2026!A:M',
            lastColLetter: 'M',
            crossColLetter: 'G',
            crossColIndex: 6,
            refNoColIndex: 3,
            actionColTitle: 'CROSS BORDER',
            targetCols: ['CLIENT', 'IFL-CLIENT', 'INV NO', 'REF NO', 'INV DAT', 'CONTAINER', 'BILL', 'PALLET: GROSS / AMOUNT'],
            allowContainerDelete: true
        },
        {
            id: 'local_supply',
            sheetName: 'LOCAL  SUPPLY',
            tabTitle: 'LOCAL EXPORT',
            cacheKey: 'cached_sheet_data_local_supply',
            fetchRange: "'LOCAL  SUPPLY'!A:J",
            lastColLetter: 'J',
            crossColLetter: 'J',
            crossColIndex: 9,
            refNoColIndex: 6,
            actionColTitle: 'CROSS BORDER',
            targetCols: ['N.O', 'CLIENT', 'INV NO', 'REF NO', 'INV DAT'],
            allowContainerDelete: false
        }
    ];

    const MONTHS = ['Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', 'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec'];

    const PROMPT = `
    Analyze shipping spreadsheet image.
    Extract all data rows. Map to exactly these 10 columns in order:
    
    1. TBL NO (If header is "Booking", map to this. This is the BILL)
    2. SHIPPER (The invoice ID)
    3. CONTAINER NO. (If header is "Container no", map to this. If content length < 11 chars, replace with "Headtruck" or "TRUCK NO." value)
    4. TYPE
    5. SEAL NO.
    6. TRUCK NO. (If header is "Headtruck", map to this. If content is truck size, replace with plate no.)
    7. DRIVER NAME
    8. CNEE
    9. DATE
    10. PALLET: GROSS (The pallet gross weight, often labeled "p: gross" or "pallet gross" or similar. Extract the raw weight value, e.g. "1234.56" or "1234")

    Return ONLY CSV format, one row per line. No headers. No labels.
    Use comma separator. Omit or replace internal commas with space.
    `;

    // =========================================================================
    // Application State
    // =========================================================================
    let currentTabIndex = parseInt(localStorage.getItem('active_tab_index') || '0', 10);
    if (isNaN(currentTabIndex) || currentTabIndex < 0 || currentTabIndex >= TABS_CONFIG.length) {
        currentTabIndex = 0;
    }

    let isEditMode = false;
    let isDarkMode = localStorage.getItem('ui_dark_mode') === 'true';
    let selectedFile = null;

    // Per-tab compact data: rows = [ [ [valStr, hexColor], ... ], ... ]
    const tabData = [[], []];
    const activeDrawer = [0, 0];
    const sortState = [
        { col: -1, dir: 'none' },
        { col: -1, dir: 'none' }
    ];
    const tabSyncing = [false, false];

    // OAuth token cache
    let cachedAccessToken = null;
    let tokenExpiresAt = 0;

    // Cross date modal state
    let pendingCrossContext = null;

    // =========================================================================
    // Date, Color & Compact Cache Helpers
    // =========================================================================
    function formatDateDDMMMYYYY(date) {
        if (!date || isNaN(date.getTime())) return '';
        const day = String(date.getDate()).padStart(2, '0');
        const month = MONTHS[date.getMonth()];
        const year = date.getFullYear();
        return `${day}-${month}-${year}`;
    }

    function toInputDateISO(date) {
        if (!date || isNaN(date.getTime())) return '';
        const y = date.getFullYear();
        const m = String(date.getMonth() + 1).padStart(2, '0');
        const d = String(date.getDate()).padStart(2, '0');
        return `${y}-${m}-${d}`;
    }

    function fromInputDateISO(isoStr) {
        const m = String(isoStr ?? '').trim().match(/^(\d{4})-(\d{2})-(\d{2})$/);
        if (!m) return null;
        return new Date(parseInt(m[1], 10), parseInt(m[2], 10) - 1, parseInt(m[3], 10));
    }

    function serialToFormattedDate(serial) {
        const num = typeof serial === 'number' ? serial : parseFloat(String(serial).trim());
        if (!isNaN(num) && /^\d+(\.\d+)?$/.test(String(serial).trim()) && num > 30000 && num < 60000) {
            const date = new Date(Math.round((num - 25569) * 86400 * 1000));
            const day = String(date.getUTCDate()).padStart(2, '0');
            const month = MONTHS[date.getUTCMonth()];
            const year = date.getUTCFullYear();
            return `${day}-${month}-${year}`;
        }
        return String(serial ?? '');
    }

    function formatDateIfSerial(val) {
        const s = String(val ?? '').trim();
        if (!s) return '';
        if (/^\d+(\.\d+)?$/.test(s)) {
            const num = parseFloat(s);
            if (num > 30000 && num < 60000) {
                return serialToFormattedDate(num);
            }
        }
        return s;
    }

    function parseFlexibleDate(str) {
        const s = String(str ?? '').trim();
        if (!s) return null;

        const m1 = s.match(/^(\d{1,2})[-/\s]([A-Za-z]{3})[-/\s](\d{4})$/);
        if (m1) {
            const monthIdx = MONTHS.findIndex(m => m.toLowerCase() === m1[2].toLowerCase());
            if (monthIdx !== -1) {
                return new Date(parseInt(m1[3], 10), monthIdx, parseInt(m1[1], 10));
            }
        }

        const m2 = s.match(/^(\d{1,2})[-/](\d{1,2})[-/](\d{4})$/);
        if (m2) {
            return new Date(parseInt(m2[3], 10), parseInt(m2[2], 10) - 1, parseInt(m2[1], 10));
        }

        const iso = fromInputDateISO(s);
        if (iso) return iso;

        const parsed = new Date(s);
        return isNaN(parsed.getTime()) ? null : parsed;
    }

    function getTodayFormattedDates() {
        const now = new Date();
        const lDay = String(now.getDate()).padStart(2, '0');
        const lMonth = MONTHS[now.getMonth()];
        const lYear = now.getFullYear();
        const localStr = `${lDay}-${lMonth}-${lYear}`.toLowerCase();

        const uDay = String(now.getUTCDate()).padStart(2, '0');
        const uMonth = MONTHS[now.getUTCMonth()];
        const uYear = now.getUTCFullYear();
        const utcStr = `${uDay}-${uMonth}-${uYear}`.toLowerCase();

        return [localStr, utcStr];
    }

    function isSameDateAsToday(cellVal) {
        const strVal = formatDateIfSerial(cellVal);
        if (!strVal) return false;

        const [localToday, utcToday] = getTodayFormattedDates();
        const lower = strVal.toLowerCase();
        if (lower === localToday || lower === utcToday) {
            return true;
        }

        const parsed = parseFlexibleDate(strVal);
        if (parsed) {
            const formatted = formatDateDDMMMYYYY(parsed).toLowerCase();
            if (formatted === localToday || formatted === utcToday) {
                return true;
            }
        }
        return false;
    }

    function rgbObjToHex(bg) {
        if (!bg || (bg.red === undefined && bg.green === undefined && bg.blue === undefined)) {
            return '';
        }
        const r = Math.min(255, Math.max(0, Math.round((bg.red || 0) * 255)));
        const g = Math.min(255, Math.max(0, Math.round((bg.green || 0) * 255)));
        const b = Math.min(255, Math.max(0, Math.round((bg.blue || 0) * 255)));
        if (r === 255 && g === 255 && b === 255) {
            return '';
        }
        return '#' + [r, g, b].map(v => v.toString(16).padStart(2, '0')).join('');
    }

    function parseHexColor(hex) {
        if (!hex || typeof hex !== 'string' || hex[0] !== '#' || (hex.length !== 7 && hex.length !== 4)) {
            return null;
        }
        if (hex.length === 4) {
            return {
                r: parseInt(hex[1] + hex[1], 16),
                g: parseInt(hex[2] + hex[2], 16),
                b: parseInt(hex[3] + hex[3], 16)
            };
        }
        return {
            r: parseInt(hex.slice(1, 3), 16),
            g: parseInt(hex.slice(3, 5), 16),
            b: parseInt(hex.slice(5, 7), 16)
        };
    }

    function isRedColor(hex) {
        const rgb = parseHexColor(hex);
        return Boolean(rgb && rgb.r > rgb.g + 15 && rgb.r > rgb.b + 15);
    }

    function isGreenColor(hex) {
        const rgb = parseHexColor(hex);
        return Boolean(rgb && rgb.g > rgb.r + 8 && rgb.g > rgb.b + 8);
    }

    function isYellowColor(hex) {
        const rgb = parseHexColor(hex);
        return Boolean(rgb && rgb.r > 180 && rgb.g > 160 && rgb.b < 140);
    }

    function extractEffectiveVal(eff) {
        if (!eff) return '';
        if (eff.stringValue !== undefined) return String(eff.stringValue);
        if (eff.numberValue !== undefined) return String(eff.numberValue);
        if (eff.boolValue !== undefined) return String(eff.boolValue);
        return '';
    }

    function rowDataToCompactRows(rowData) {
        if (!Array.isArray(rowData)) return [];
        const result = [];
        let lastNonEmptyRow = -1;

        for (let i = 0; i < rowData.length; i++) {
            const values = rowData[i]?.values || [];
            const row = [];
            let hasContent = false;
            for (let c = 0; c < values.length; c++) {
                const cell = values[c];
                const valStr = extractEffectiveVal(cell?.effectiveValue);
                const hex = rgbObjToHex(cell?.effectiveFormat?.backgroundColor);
                if (valStr !== '' || hex !== '') {
                    hasContent = true;
                }
                row.push([valStr, hex]);
            }
            result.push(row);
            if (hasContent) {
                lastNonEmptyRow = i;
            }
        }

        return lastNonEmptyRow >= 0 ? result.slice(0, lastNonEmptyRow + 1) : [];
    }

    function normalizeCachedRows(raw) {
        if (!Array.isArray(raw) || raw.length === 0) return [];
        if (raw[0] && !Array.isArray(raw[0]) && Array.isArray(raw[0].values)) {
            return rowDataToCompactRows(raw);
        }
        return raw.map(row => {
            if (!Array.isArray(row)) return [];
            return row.map(cell => {
                if (Array.isArray(cell)) {
                    return [String(cell[0] ?? ''), String(cell[1] ?? '')];
                }
                return [String(cell ?? ''), ''];
            });
        });
    }

    function saveTabCache(tabIdx) {
        const tab = TABS_CONFIG[tabIdx];
        try {
            localStorage.setItem(tab.cacheKey, JSON.stringify(tabData[tabIdx]));
        } catch (e) {
            log(`WARNING: Could not persist cache for [${tab.tabTitle}]: ${e.message}`);
        }
    }

    function getCellVal(row, colIdx) {
        if (!row || colIdx < 0 || colIdx >= row.length) return '';
        return String(row[colIdx]?.[0] ?? '');
    }

    function getCellColor(row, colIdx) {
        if (!row || colIdx < 0 || colIdx >= row.length) return '';
        return String(row[colIdx]?.[1] ?? '');
    }

    // =========================================================================
    // Logging, Offline Status & Theme
    // =========================================================================
    function log(message) {
        const text = String(message ?? '');
        if (logContainer) {
            const div = document.createElement('div');
            div.textContent = `> ${new Date().toLocaleTimeString()}: ${text}`;
            logContainer.appendChild(div);
            logContainer.scrollTop = logContainer.scrollHeight;
        }
        if (statusMessageLabel) {
            statusMessageLabel.textContent = text;
        }
    }

    function updateOnlineStatus(announce = false) {
        const online = navigator.onLine !== false;
        if (offlineBadge) {
            offlineBadge.classList.toggle('hidden', online);
        }
        if (!online) {
            if (announce) {
                log('Offline — showing cached data.');
            } else if (statusMessageLabel && statusMessageLabel.textContent === 'Ready') {
                statusMessageLabel.textContent = 'Offline — showing cached data';
            }
        } else if (announce) {
            log('Connection restored.');
        }
    }

    window.addEventListener('online', () => updateOnlineStatus(true));
    window.addEventListener('offline', () => updateOnlineStatus(true));

    function applyTheme() {
        document.documentElement.setAttribute('data-theme', isDarkMode ? 'dark' : 'light');
        if (themeIconSlot) {
            themeIconSlot.innerHTML = isDarkMode ? ICONS.sun : ICONS.moon;
        }
        if (themeToggleBtn) {
            themeToggleBtn.title = isDarkMode ? 'Switch to Light Theme' : 'Switch to Dark Theme';
        }
    }

    function toggleTheme() {
        isDarkMode = !isDarkMode;
        localStorage.setItem('ui_dark_mode', String(isDarkMode));
        applyTheme();
    }

    // =========================================================================
    // Collapsible Header Panels
    // =========================================================================
    function setPanelVisible(panel, btn, visible) {
        if (!panel) return;
        panel.classList.toggle('hidden', !visible);
        if (btn) {
            btn.classList.toggle('btn-active', visible);
        }
    }

    function togglePanel(panel, btn) {
        if (!panel) return false;
        const opening = panel.classList.contains('hidden');
        setPanelVisible(panel, btn, opening);
        return opening;
    }

    if (toggleSettingsBtn) {
        toggleSettingsBtn.addEventListener('click', () => {
            togglePanel(settingsContainer, toggleSettingsBtn);
        });
    }
    if (closeSettingsBtn) {
        closeSettingsBtn.addEventListener('click', () => {
            setPanelVisible(settingsContainer, toggleSettingsBtn, false);
        });
    }

    if (toggleAiEntryBtn) {
        toggleAiEntryBtn.addEventListener('click', () => {
            const opened = togglePanel(aiEntryCard, toggleAiEntryBtn);
            if (opened && invoiceIdsInput) {
                invoiceIdsInput.focus();
            }
        });
    }

    if (toggleLogBtn) {
        toggleLogBtn.addEventListener('click', () => {
            togglePanel(logCard, toggleLogBtn);
        });
    }
    if (clearLogBtn && logContainer) {
        clearLogBtn.addEventListener('click', () => {
            logContainer.innerHTML = '';
        });
    }

    if (themeToggleBtn) {
        themeToggleBtn.addEventListener('click', toggleTheme);
    }

    if (shortcutsBtn && shortcutsModal) {
        shortcutsBtn.addEventListener('click', () => {
            shortcutsModal.classList.remove('hidden');
        });
    }
    if (closeShortcutsBtn && shortcutsModal) {
        closeShortcutsBtn.addEventListener('click', () => {
            shortcutsModal.classList.add('hidden');
        });
    }
    if (shortcutsModal) {
        shortcutsModal.addEventListener('click', (e) => {
            if (e.target === shortcutsModal) {
                shortcutsModal.classList.add('hidden');
            }
        });
    }

    // =========================================================================
    // Edit Mode Toggle
    // =========================================================================
    function setEditMode(enabled) {
        isEditMode = enabled;
        if (editModeToggleBtn) {
            editModeToggleBtn.classList.toggle('btn-warning', isEditMode);
        }
        if (editModeIconSlot) {
            editModeIconSlot.innerHTML = isEditMode ? ICONS.edit : ICONS.lock;
        }
        if (editModeLabel) {
            editModeLabel.textContent = isEditMode ? 'Edit: ON' : 'Edit: OFF';
        }
        log(isEditMode ? 'Edit mode enabled. Revision & clear controls are now visible.' : 'Edit mode disabled.');
        renderActiveTab();
    }

    if (editModeToggleBtn) {
        editModeToggleBtn.addEventListener('click', () => setEditMode(!isEditMode));
    }

    // =========================================================================
    // Tab Switching & Navigation Counts
    // =========================================================================
    function getValidRowCount(tabIdx) {
        const rows = tabData[tabIdx];
        if (!rows || rows.length === 0) return 0;
        const { validRows } = analyzeTabRows(tabIdx, rows);
        return validRows.length;
    }

    function updateTabNavCounts() {
        TABS_CONFIG.forEach((cfg, idx) => {
            const btn = document.getElementById(`tabBtn${idx}`);
            if (!btn) return;
            const count = getValidRowCount(idx);
            btn.textContent = count > 0 ? `${cfg.tabTitle} (${count})` : cfg.tabTitle;
            btn.classList.toggle('active', idx === currentTabIndex);
        });
    }

    function updateSyncButtonUI() {
        const tab = TABS_CONFIG[currentTabIndex];
        const syncing = tabSyncing[currentTabIndex];
        if (fetchBtn) {
            fetchBtn.disabled = syncing;
        }
        if (fetchBtnIconSlot) {
            fetchBtnIconSlot.innerHTML = syncing ? ICONS.spinner : ICONS.refresh;
        }
        if (fetchBtnText) {
            fetchBtnText.textContent = syncing ? 'Syncing...' : `Sync ${tab.tabTitle}`;
        }
    }

    function switchTab(newIndex) {
        if (newIndex < 0 || newIndex >= TABS_CONFIG.length) return;
        currentTabIndex = newIndex;
        localStorage.setItem('active_tab_index', String(currentTabIndex));
        updateSyncButtonUI();
        renderActiveTab();
        const tab = TABS_CONFIG[currentTabIndex];
        if (tabData[currentTabIndex].length > 0) {
            log(`Switched to [${tab.tabTitle}] (${getValidRowCount(currentTabIndex)} rows).`);
        } else {
            log(`No local cache for [${tab.tabTitle}]. Tap "Sync ${tab.tabTitle}" to load.`);
        }
    }

    document.querySelectorAll('#sheetTabs .seg-btn').forEach(btn => {
        btn.addEventListener('click', () => {
            const idx = parseInt(btn.getAttribute('data-tab-index'), 10);
            switchTab(idx);
        });
    });

    // =========================================================================
    // Settings Load / Save / Clear
    // =========================================================================
    function loadSettings() {
        try {
            geminiKeyInput.value = localStorage.getItem('gemini_api_key') || '';
            geminiModelInput.value = localStorage.getItem('gemini_model') || 'gemini-3.1-flash-lite-preview';
            spreadsheetIdInput.value = localStorage.getItem('spreadsheet_id') || '';
            serviceAccountInput.value = localStorage.getItem('service_account_json') || '';

            const legacyCached = localStorage.getItem('cached_sheet_data');
            if (legacyCached && !localStorage.getItem('cached_sheet_data_2026')) {
                localStorage.setItem('cached_sheet_data_2026', legacyCached);
            }

            TABS_CONFIG.forEach((tab, idx) => {
                const rawStr = localStorage.getItem(tab.cacheKey);
                if (rawStr) {
                    try {
                        const parsed = JSON.parse(rawStr);
                        const wasLegacy = Array.isArray(parsed) && parsed.length > 0 && !Array.isArray(parsed[0]) && Array.isArray(parsed[0].values);
                        tabData[idx] = normalizeCachedRows(parsed);
                        if (wasLegacy) {
                            saveTabCache(idx);
                        }
                    } catch (e) {
                        console.error(`Failed to parse cache for ${tab.tabTitle}`, e);
                        tabData[idx] = [];
                    }
                } else {
                    tabData[idx] = [];
                }
            });
        } catch (e) {
            console.error('Error loading settings/cache:', e);
        }

        applyTheme();
        updateSyncButtonUI();
        renderActiveTab();
        updateOnlineStatus(false);

        const activeTab = TABS_CONFIG[currentTabIndex];
        const rowCount = getValidRowCount(currentTabIndex);
        if (rowCount > 0) {
            const suffix = navigator.onLine === false ? ' (offline cache)' : '';
            log(`Loaded ${rowCount} cached rows for '${activeTab.tabTitle}'${suffix}.`);
        } else if (navigator.onLine === false) {
            log('Offline — no cached rows saved yet.');
        } else {
            log('Ready');
        }
    }

    saveSettingsBtn.addEventListener('click', () => {
        localStorage.setItem('gemini_api_key', geminiKeyInput.value.trim());
        localStorage.setItem('gemini_model', geminiModelInput.value.trim());
        localStorage.setItem('spreadsheet_id', spreadsheetIdInput.value.trim());
        localStorage.setItem('service_account_json', serviceAccountInput.value.trim());
        cachedAccessToken = null;
        tokenExpiresAt = 0;
        log('Configuration updated and saved to local cache.');
        setPanelVisible(settingsContainer, toggleSettingsBtn, false);
    });

    clearSettingsBtn.addEventListener('click', () => {
        if (!confirm('Clear all cached credentials and sheet data from this device?')) {
            return;
        }
        localStorage.clear();
        cachedAccessToken = null;
        tokenExpiresAt = 0;
        isDarkMode = false;
        tabData[0] = [];
        tabData[1] = [];
        activeDrawer[0] = 0;
        activeDrawer[1] = 0;
        loadSettings();
        log('Local storage cache cleared.');
    });

    // =========================================================================
    // Image Drag / Drop / Paste / URL (AI Data Entry)
    // =========================================================================
    dropZone.addEventListener('click', () => imageInput.click());

    dropZone.addEventListener('dragover', (e) => {
        e.preventDefault();
        dropZone.classList.add('drag-over');
    });

    dropZone.addEventListener('dragleave', (e) => {
        e.preventDefault();
        dropZone.classList.remove('drag-over');
    });

    dropZone.addEventListener('drop', (e) => {
        e.preventDefault();
        dropZone.classList.remove('drag-over');
        if (e.dataTransfer.files && e.dataTransfer.files.length > 0) {
            handleImageFile(e.dataTransfer.files[0]);
        }
    });

    imageInput.addEventListener('change', (e) => {
        if (e.target.files && e.target.files.length > 0) {
            handleImageFile(e.target.files[0]);
        }
    });

    document.addEventListener('paste', (e) => {
        if (!e.clipboardData) return;
        const items = e.clipboardData.items;
        for (let i = 0; i < items.length; i++) {
            if (items[i].type.indexOf('image') !== -1) {
                const file = items[i].getAsFile();
                if (file) {
                    handleImageFile(file);
                    e.preventDefault();
                    return;
                }
            }
        }
        if (e.clipboardData.files && e.clipboardData.files.length > 0) {
            handleImageFile(e.clipboardData.files[0]);
            e.preventDefault();
        }
    });

    imagePathInput.addEventListener('input', () => {
        if (imagePathInput.value.trim()) {
            selectedFile = null;
            imagePreview.classList.add('hidden');
            fileNameDisplay.textContent = 'Using Web URL';
            fileNameDisplay.classList.remove('hidden');
        }
    });

    if (toggleUrlInput && urlInputContainer) {
        toggleUrlInput.addEventListener('click', (e) => {
            e.preventDefault();
            urlInputContainer.classList.toggle('hidden');
        });
    }

    function handleImageFile(file) {
        if (!file.type.startsWith('image/')) {
            alert('Please provide an image file.');
            return;
        }
        selectedFile = file;
        imagePathInput.value = '';

        const reader = new FileReader();
        reader.onload = (e) => {
            imagePreview.src = e.target.result;
            imagePreview.classList.remove('hidden');
            fileNameDisplay.textContent = file.name || 'Pasted Image';
            fileNameDisplay.classList.remove('hidden');
        };
        reader.readAsDataURL(file);
    }

    function fileToBase64(file) {
        return new Promise((resolve, reject) => {
            const reader = new FileReader();
            reader.readAsDataURL(file);
            reader.onload = () => resolve(reader.result.split(',')[1]);
            reader.onerror = error => reject(error);
        });
    }

    // =========================================================================
    // Native Web Crypto RS256 JWT Signing & Google OAuth (Zero jsrsasign CDN)
    // =========================================================================
    function bytesToBase64Url(bytes) {
        let binary = '';
        for (let i = 0; i < bytes.length; i++) {
            binary += String.fromCharCode(bytes[i]);
        }
        return btoa(binary).replace(/\+/g, '-').replace(/\//g, '_').replace(/=+$/, '');
    }

    function strToBase64Url(str) {
        return bytesToBase64Url(new TextEncoder().encode(str));
    }

    function pemToPkcs8Bytes(pem) {
        const cleaned = String(pem || '')
            .replace(/\\n/g, '\n')
            .replace(/-----BEGIN [^-]+-----/g, '')
            .replace(/-----END [^-]+-----/g, '')
            .replace(/\s+/g, '');
        const binary = atob(cleaned);
        const bytes = new Uint8Array(binary.length);
        for (let i = 0; i < binary.length; i++) {
            bytes[i] = binary.charCodeAt(i);
        }
        return bytes;
    }

    async function signJwtRS256(headerObj, payloadObj, pemPrivateKey) {
        if (!window.crypto || !window.crypto.subtle) {
            throw new Error('Web Crypto API is unavailable in this WebView.');
        }
        const signingInput = `${strToBase64Url(JSON.stringify(headerObj))}.${strToBase64Url(JSON.stringify(payloadObj))}`;
        const keyBytes = pemToPkcs8Bytes(pemPrivateKey);
        const cryptoKey = await window.crypto.subtle.importKey(
            'pkcs8',
            keyBytes.buffer,
            { name: 'RSASSA-PKCS1-v1_5', hash: 'SHA-256' },
            false,
            ['sign']
        );
        const signatureBuf = await window.crypto.subtle.sign(
            'RSASSA-PKCS1-v1_5',
            cryptoKey,
            new TextEncoder().encode(signingInput)
        );
        return `${signingInput}.${bytesToBase64Url(new Uint8Array(signatureBuf))}`;
    }

    function getServiceAccount() {
        const raw = serviceAccountInput.value.trim();
        if (!raw) {
            throw new Error('Service Account JSON is missing in Settings.');
        }
        try {
            return JSON.parse(raw);
        } catch (e) {
            throw new Error('Invalid Service Account JSON format.');
        }
    }

    async function getGoogleAccessToken(sa, forceRefresh = false) {
        if (!forceRefresh && cachedAccessToken && Date.now() < tokenExpiresAt - 60000) {
            return cachedAccessToken;
        }

        const header = { alg: 'RS256', typ: 'JWT' };
        const now = Math.floor(Date.now() / 1000);
        const payload = {
            iss: sa.client_email,
            scope: 'https://www.googleapis.com/auth/spreadsheets',
            aud: 'https://oauth2.googleapis.com/token',
            exp: now + 3600,
            iat: now
        };

        const sJWT = await signJwtRS256(header, payload, sa.private_key);
        const resp = await fetch('https://oauth2.googleapis.com/token', {
            method: 'POST',
            headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
            body: `grant_type=urn:ietf:params:oauth:grant-type:jwt-bearer&assertion=${sJWT}`
        });

        if (!resp.ok) {
            const error = await resp.json().catch(() => ({}));
            throw new Error(`Google Auth error: ${error.error_description || error.error || resp.statusText}`);
        }

        const data = await resp.json();
        cachedAccessToken = data.access_token;
        tokenExpiresAt = Date.now() + (Number(data.expires_in) || 3600) * 1000;
        return cachedAccessToken;
    }

    async function authorizedFetch(url, options = {}, sa = null) {
        const account = sa || getServiceAccount();
        let token = await getGoogleAccessToken(account, false);
        const headers = { ...(options.headers || {}), Authorization: `Bearer ${token}` };
        let resp = await fetch(url, { ...options, headers });

        if (resp.status === 401) {
            log('Access token expired. Re-authenticating with Google...');
            token = await getGoogleAccessToken(account, true);
            const retryHeaders = { ...(options.headers || {}), Authorization: `Bearer ${token}` };
            resp = await fetch(url, { ...options, headers: retryHeaders });
        }
        return resp;
    }

    // =========================================================================
    // Gemini OCR & Sheets Append
    // =========================================================================
    async function callGemini(apiKey, base64Image, clientIds, modelName) {
        const model = modelName || 'gemini-3.1-flash-lite-preview';
        const url = `https://generativelanguage.googleapis.com/v1beta/models/${model}:generateContent?key=${apiKey}`;
        const body = {
            contents: [{
                parts: [
                    { text: PROMPT },
                    { inline_data: { mime_type: 'image/jpeg', data: base64Image } }
                ]
            }]
        };

        const resp = await fetch(url, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify(body)
        });

        if (!resp.ok) {
            const error = await resp.json().catch(() => ({}));
            throw new Error(`Gemini API error: ${error.error?.message || resp.statusText}`);
        }

        const data = await resp.json();
        const text = data.candidates[0].content.parts[0].text;
        const lines = text.trim().split('\n').filter(l => l.trim().length > 0);

        return lines.map((line, index) => {
            const cols = line.split(',').map(c => c.trim());
            if (cols.length === 9 && /^[A-Z]{4}-?\d{7}$/i.test(cols[1])) {
                cols.unshift('');
            }
            while (cols.length < 10) {
                cols.push('');
            }
            const finalCols = cols.slice(0, 10);
            if (index < clientIds.length) {
                finalCols[1] = clientIds[index];
            }
            return finalCols;
        });
    }

    async function appendToGoogleSheets(spreadsheetId, rows, sa) {
        const url = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}/values/CONTAINER!A1:append?valueInputOption=USER_ENTERED`;
        const formattedRows = rows.map(row => {
            const r = [...row];
            while (r.length < 10) r.push('');
            return [...r.slice(0, 9), '', '', r[9]];
        });

        const resp = await authorizedFetch(url, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ values: formattedRows })
        }, sa);

        if (!resp.ok) {
            const error = await resp.json().catch(() => ({}));
            throw new Error(`Google Sheets Append error: ${error.error?.message || resp.statusText}`);
        }
    }

    async function handleExtractAndSync() {
        if (navigator.onLine === false) {
            alert('You are currently offline. Connect to the internet to extract and sync.');
            return;
        }
        const invoiceIds = invoiceIdsInput.value.trim().split(/[,\n]+/).map(id => id.trim()).filter(Boolean);
        const geminiKey = geminiKeyInput.value.trim();
        const geminiModel = geminiModelInput.value.trim() || 'gemini-3.1-flash-lite-preview';
        const spreadsheetId = spreadsheetIdInput.value.trim();
        const saJson = serviceAccountInput.value.trim();
        const urlInput = imagePathInput.value.trim();

        if ((!selectedFile && !urlInput) || !invoiceIds.length || !geminiKey || !spreadsheetId || !saJson) {
            alert('Please complete all fields (Image, Invoice IDs, and Settings).');
            return;
        }

        try {
            processBtn.disabled = true;
            processBtn.innerHTML = `${ICONS.spinner} Processing...`;

            let base64Image = null;
            if (selectedFile) {
                log('Reading local image file...');
                base64Image = await fileToBase64(selectedFile);
            } else {
                log(`Fetching image from URL: ${urlInput}`);
                try {
                    const resp = await fetch(urlInput);
                    if (!resp.ok) throw new Error('Failed to fetch image from URL');
                    const blob = await resp.blob();
                    base64Image = await fileToBase64(blob);
                } catch (e) {
                    throw new Error('Could not load image from URL. Please select, drop, or paste the image instead.');
                }
            }

            log('Sending manifest image to Gemini...');
            const extractedRows = await callGemini(geminiKey, base64Image, invoiceIds, geminiModel);
            log(`Extracted ${extractedRows.length} row(s).`);

            const sa = getServiceAccount();
            log('Pushing extracted rows to CONTAINER sheet...');
            await appendToGoogleSheets(spreadsheetId, extractedRows, sa);
            log('Successfully pushed to Google Sheets.');

            await syncTab(currentTabIndex);
        } catch (err) {
            log(`ERROR: ${err.message}`);
            alert(err.message);
        } finally {
            processBtn.disabled = false;
            processBtn.innerHTML = `${ICONS.bolt} Extract &amp; Sync`;
        }
    }

    processBtn.addEventListener('click', handleExtractAndSync);
    invoiceIdsInput.addEventListener('keydown', (e) => {
        if (e.key === 'Enter' && !processBtn.disabled) {
            e.preventDefault();
            handleExtractAndSync();
        }
    });

    // =========================================================================
    // Two-Phase Delta Sync Engine (Parity with MainWindow.cpp)
    // =========================================================================
    function isRowActiveForColorCheck(tabIdx, row, todayStr) {
        if (!row || row.length === 0) return false;

        if (tabIdx === 0) {
            const client = getCellVal(row, 1);
            const invNo = getCellVal(row, 2);
            const refNo = getCellVal(row, 3);
            const cLower = client.toLowerCase();
            const iLower = invNo.toLowerCase();
            if (cLower === 'client' || iLower === 'invoice_no' || iLower === 'invoice' || iLower === 'invoice no') {
                return false;
            }
            if (!client && !invNo && !refNo) return false;

            if (isRedColor(getCellColor(row, 3))) return true;

            const crossVal = formatDateIfSerial(getCellVal(row, 6));
            if (!crossVal) return true;
            if (crossVal.toLowerCase() === todayStr.toLowerCase()) return true;
            if (isGreenColor(getCellColor(row, 6))) return true;

            const containerVal = getCellVal(row, 8).trim();
            const billVal = getCellVal(row, 9).trim();
            if (!containerVal || !billVal) return true;

            return false;
        } else {
            const noVal = getCellVal(row, 0);
            const clientName = getCellVal(row, 1);
            const invNo = getCellVal(row, 5);
            const refNo = getCellVal(row, 6);
            const nLower = noVal.toLowerCase();
            const iLower = invNo.toLowerCase();
            const cLower = clientName.toLowerCase();
            if (nLower === 'n.o' || nLower === 'no' || iLower === 'invoice no' || iLower === 'invoice_no' || cLower === 'client name') {
                return false;
            }
            if (!invNo && !refNo) return false;

            if (isRedColor(getCellColor(row, 6))) return true;

            const crossVal = formatDateIfSerial(getCellVal(row, 9));
            if (!crossVal) return true;
            if (crossVal.toLowerCase() === todayStr.toLowerCase()) return true;
            if (isGreenColor(getCellColor(row, 9))) return true;

            return false;
        }
    }

    function coalesceRowRanges(sheetName, lastColLetter, rows, maxGap = 5) {
        if (!rows || rows.length === 0) return [];
        const sheetRef = sheetName.includes(' ') ? `'${sheetName}'` : sheetName;
        const ranges = [];
        let rangeStart = rows[0];
        let rangeEnd = rows[0];

        for (let i = 1; i < rows.length; i++) {
            const r = rows[i];
            if (r <= rangeEnd + maxGap) {
                rangeEnd = r;
            } else {
                ranges.push(`${sheetRef}!A${rangeStart + 1}:${lastColLetter}${rangeEnd + 1}`);
                rangeStart = r;
                rangeEnd = r;
            }
        }
        ranges.push(`${sheetRef}!A${rangeStart + 1}:${lastColLetter}${rangeEnd + 1}`);
        return ranges;
    }

    async function syncTab(tabIdx) {
        if (tabIdx < 0 || tabIdx >= TABS_CONFIG.length) return;
        const tab = TABS_CONFIG[tabIdx];

        if (navigator.onLine === false) {
            log(`Offline — showing cached data for '${tab.tabTitle}'.`);
            return;
        }

        const spreadsheetId = spreadsheetIdInput.value.trim();
        if (!spreadsheetId || !serviceAccountInput.value.trim()) {
            alert('Please provide Spreadsheet ID and Service Account JSON in Settings.');
            setPanelVisible(settingsContainer, toggleSettingsBtn, true);
            return;
        }
        if (tabSyncing[tabIdx]) return;

        const t0 = performance.now();
        tabSyncing[tabIdx] = true;
        if (tabIdx === currentTabIndex) updateSyncButtonUI();

        try {
            const sa = getServiceAccount();

            // Cold Sync when local cache is empty
            if (!tabData[tabIdx] || tabData[tabIdx].length === 0) {
                log(`Cold sync: fetching full '${tab.sheetName}' sheet...`);
                const fields = 'sheets(data(rowData(values(effectiveValue,effectiveFormat(backgroundColor)))))';
                const url = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}?ranges=${encodeURIComponent(tab.fetchRange)}&fields=${encodeURIComponent(fields)}`;
                const resp = await authorizedFetch(url, {}, sa);

                if (!resp.ok) {
                    const error = await resp.json().catch(() => ({}));
                    throw new Error(`Google Sheets Fetch error: ${error.error?.message || resp.statusText}`);
                }

                const data = await resp.json();
                const rowData = data.sheets?.[0]?.data?.[0]?.rowData || [];
                tabData[tabIdx] = rowDataToCompactRows(rowData);
                saveTabCache(tabIdx);

                if (tabIdx === currentTabIndex) {
                    renderActiveTab();
                } else {
                    updateTabNavCounts();
                }

                const elapsed = Math.round(performance.now() - t0);
                log(`Full sync complete for '${tab.tabTitle}' in ${elapsed} ms (${tabData[tabIdx].length} rows).`);
                return;
            }

            // Fast Delta Sync Phase 1: Values only
            log(`Fast delta sync: scanning '${tab.sheetName}' values...`);
            const valuesUrl = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}/values/${encodeURIComponent(tab.fetchRange)}?valueRenderOption=UNFORMATTED_VALUE&dateTimeRenderOption=SERIAL_NUMBER`;
            const valuesResp = await authorizedFetch(valuesUrl, {}, sa);

            if (!valuesResp.ok) {
                const error = await valuesResp.json().catch(() => ({}));
                throw new Error(`Values fetch failed: ${error.error?.message || valuesResp.statusText}`);
            }

            const valuesData = await valuesResp.json();
            const rawValueRows = valuesData.values || [];
            const valueRows = rawValueRows.map(row =>
                (Array.isArray(row) ? row : []).map(v => (v === null || v === undefined ? '' : String(v)))
            );

            const oldRows = tabData[tabIdx];
            const oldCount = oldRows.length;
            const newCount = valueRows.length;
            const todayStr = formatDateDDMMMYYYY(new Date());
            const recentTailWindow = 30;

            const mergedRows = [];
            const changedValueRows = [];
            const rowsNeedingColors = [];

            for (let r = 0; r < newCount; r++) {
                const newVals = valueRows[r];
                let valuesIdentical = false;

                if (r < oldCount) {
                    const oldRow = oldRows[r];
                    const maxCols = Math.max(newVals.length, oldRow.length);
                    valuesIdentical = true;
                    for (let c = 0; c < maxCols; c++) {
                        const newV = c < newVals.length ? newVals[c] : '';
                        const oldV = c < oldRow.length ? oldRow[c][0] : '';
                        if (newV !== oldV) {
                            valuesIdentical = false;
                            break;
                        }
                    }
                }

                if (valuesIdentical) {
                    mergedRows.push(oldRows[r]);
                    if (r >= newCount - recentTailWindow || isRowActiveForColorCheck(tabIdx, oldRows[r], todayStr)) {
                        rowsNeedingColors.push(r);
                    }
                } else {
                    const newRow = newVals.map((val, c) => {
                        const preservedColor = (r < oldCount && c < oldRows[r].length) ? oldRows[r][c][1] : '';
                        return [val, preservedColor];
                    });
                    mergedRows.push(newRow);
                    changedValueRows.push(r);
                    rowsNeedingColors.push(r);
                }
            }

            tabData[tabIdx] = mergedRows;
            const rowsTruncated = newCount < oldCount;

            if (changedValueRows.length > 0 || rowsTruncated) {
                saveTabCache(tabIdx);
                if (tabIdx === currentTabIndex) {
                    renderActiveTab();
                } else {
                    updateTabNavCounts();
                }
            }

            if (rowsNeedingColors.length === 0) {
                const elapsed = Math.round(performance.now() - t0);
                log(`Fast delta sync complete for '${tab.tabTitle}' in ${elapsed} ms (0 changes).`);
                return;
            }

            // Fast Delta Sync Phase 2: Coalesced background colors
            let colorRanges;
            if (newCount > 50 && rowsNeedingColors.length > Math.floor((newCount * 6) / 10)) {
                const sheetRef = tab.sheetName.includes(' ') ? `'${tab.sheetName}'` : tab.sheetName;
                colorRanges = [`${sheetRef}!A1:${tab.lastColLetter}${newCount}`];
            } else {
                colorRanges = coalesceRowRanges(tab.sheetName, tab.lastColLetter, rowsNeedingColors, 5);
                if (colorRanges.length > 35) {
                    colorRanges = coalesceRowRanges(tab.sheetName, tab.lastColLetter, rowsNeedingColors, 20);
                }
            }

            const diffElapsed = Math.round(performance.now() - t0);
            log(`Values diffed in ${diffElapsed} ms (${changedValueRows.length} row(s) changed). Fetching colors for ${rowsNeedingColors.length}/${newCount} row(s) in ${colorRanges.length} range(s)...`);

            const queryParts = colorRanges.map(r => `ranges=${encodeURIComponent(r)}`);
            queryParts.push(`fields=${encodeURIComponent('sheets(data(startRow,rowData(values(effectiveFormat(backgroundColor)))))')}`);
            const colorUrl = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}?${queryParts.join('&')}`;

            const colorResp = await authorizedFetch(colorUrl, {}, sa);
            if (!colorResp.ok) {
                const error = await colorResp.json().catch(() => ({}));
                throw new Error(`Color delta fetch failed: ${error.error?.message || colorResp.statusText}`);
            }

            const colorDoc = await colorResp.json();
            const dataBlocks = colorDoc.sheets?.[0]?.data || [];
            const rowColorsMap = new Map();

            dataBlocks.forEach(block => {
                const startRow = block.startRow || 0;
                const rowData = block.rowData || [];
                rowData.forEach((rd, i) => {
                    const colors = (rd.values || []).map(v => rgbObjToHex(v?.effectiveFormat?.backgroundColor));
                    rowColorsMap.set(startRow + i, colors);
                });
            });

            const colorChangedRows = [];
            rowsNeedingColors.forEach(r => {
                if (r < 0 || r >= tabData[tabIdx].length) return;
                const newColors = rowColorsMap.get(r) || [];
                const row = tabData[tabIdx][r];
                const maxCols = Math.max(row.length, newColors.length);
                let rowModified = false;

                for (let c = 0; c < maxCols; c++) {
                    const targetColor = c < newColors.length ? newColors[c] : '';
                    if (c < row.length) {
                        if (row[c][1] !== targetColor) {
                            row[c][1] = targetColor;
                            rowModified = true;
                        }
                    } else if (targetColor !== '') {
                        while (row.length < c) {
                            row.push(['', '']);
                        }
                        row.push(['', targetColor]);
                        rowModified = true;
                    }
                }
                if (rowModified) {
                    colorChangedRows.push(r);
                }
            });

            if (colorChangedRows.length > 0) {
                saveTabCache(tabIdx);
                if (tabIdx === currentTabIndex) {
                    renderActiveTab();
                } else {
                    updateTabNavCounts();
                }
            }

            const totalElapsed = Math.round(performance.now() - t0);
            log(`Delta sync complete for '${tab.tabTitle}' in ${totalElapsed} ms (${colorChangedRows.length} color-updated row(s)).`);
        } catch (err) {
            log(`ERROR syncing '${tab.tabTitle}': ${err.message}`);
            alert(`Sync failed for ${tab.tabTitle}: ${err.message}`);
        } finally {
            tabSyncing[tabIdx] = false;
            if (tabIdx === currentTabIndex) updateSyncButtonUI();
        }
    }

    async function syncBothTabs() {
        await Promise.all([syncTab(0), syncTab(1)]);
    }

    fetchBtn.addEventListener('click', () => syncTab(currentTabIndex));

    // =========================================================================
    // Row Analysis, KPI Strip & 3 Collapsible Alert Drawers
    // =========================================================================
    function resolveColumns(tabIdx, rows) {
        const tab = TABS_CONFIG[tabIdx];
        const headers = rows.length > 0
            ? rows[0].map(cell => String(cell?.[0] ?? '').toUpperCase().trim())
            : [];

        const colMap = [];
        tab.targetCols.forEach(tc => {
            let colIndex = -1;
            if (headers.length > 0) {
                if (tc === 'N.O') {
                    colIndex = headers.findIndex(h => h === 'N.O' || h === 'NO' || h === 'NO.' || h.includes('N.O') || h.includes('NO.'));
                } else if (tc === 'CLIENT') {
                    colIndex = headers.findIndex(h => h === 'CLIENT' || h === 'CLIENT NAME' || h === 'CUSTOMER');
                    if (colIndex === -1) colIndex = headers.findIndex(h => h.includes('CLIENT') && !h.includes('IFL'));
                } else if (tc === 'IFL-CLIENT') {
                    colIndex = headers.findIndex(h => h.includes('IFL-CLIENT') || h.includes('IFL CLIENT') || h.includes('IFL'));
                } else if (tc === 'INV DAT') {
                    colIndex = headers.findIndex(h => h.includes('INV DAT') || h.includes('INV DATE') || h.includes('DATE'));
                } else if (tc === 'INV NO') {
                    colIndex = headers.findIndex(h => h.includes('INV NO') || h.includes('INVOICE') || h.includes('INV'));
                } else if (tc === 'REF NO') {
                    colIndex = headers.findIndex(h => h.includes('REF NO') || h.includes('REF'));
                } else if (tc === 'PALLET: GROSS / AMOUNT' || tc.includes('GROSS') || tc.includes('AMOUNT')) {
                    colIndex = headers.findIndex(h => h.includes('GROSS') || h.includes('AMOUNT') || h.includes('PALLET'));
                } else {
                    colIndex = headers.findIndex(h => h.includes(tc));
                }
            }

            if (colIndex === -1) {
                if (tabIdx === 1) {
                    if (tc === 'N.O') colIndex = 0;
                    else if (tc === 'CLIENT') colIndex = 1;
                    else if (tc === 'INV NO') colIndex = 5;
                    else if (tc === 'REF NO') colIndex = 6;
                    else if (tc === 'INV DAT') colIndex = 8;
                } else {
                    if (tc === 'CLIENT') colIndex = 1;
                    else if (tc === 'IFL-CLIENT') colIndex = 10;
                    else if (tc === 'INV NO') colIndex = 2;
                    else if (tc === 'REF NO') colIndex = 3;
                    else if (tc === 'INV DAT') colIndex = 5;
                    else if (tc === 'CONTAINER') colIndex = 8;
                    else if (tc === 'BILL') colIndex = 9;
                    else if (tc === 'PALLET: GROSS / AMOUNT' || tc.includes('GROSS') || tc.includes('AMOUNT')) colIndex = 12;
                }
            }

            if (colIndex !== -1) {
                colMap.push({ name: tc, index: colIndex });
            }
        });

        let refNoColIdx = tab.refNoColIndex;
        let crossColIdx = tab.crossColIndex;
        if (headers.length > 0) {
            const dynRef = headers.findIndex(h => h === 'REF NO' || h.includes('REF NO') || h === 'REF');
            if (dynRef !== -1) refNoColIdx = dynRef;
            const dynCross = headers.findIndex(h => h === 'CROSS BORDER' || h === 'CROSS' || h.includes('CROSS') || h.includes('ACTUAL LOADING DATE'));
            if (dynCross !== -1) crossColIdx = dynCross;
        }

        const invCol = colMap.find(c => c.name === 'INV NO') || { index: tabIdx === 1 ? 5 : 2 };
        const clientCol = colMap.find(c => c.name === 'CLIENT') || { index: 1 };
        const noCol = colMap.find(c => c.name === 'N.O') || { index: 0 };

        return { colMap, invCol, clientCol, noCol, refNoColIdx, crossColIdx };
    }

    function analyzeTabRows(tabIdx, rows) {
        const meta = resolveColumns(tabIdx, rows);
        const validRows = [];
        const redInvoices = [];
        const crossTodayInvoices = [];
        const undecidedInvoices = [];

        const todayStr = formatDateDDMMMYYYY(new Date());

        for (let i = rows.length - 1; i >= 0; i--) {
            const row = rows[i];
            if (!row || row.length === 0) continue;

            const clientVal = getCellVal(row, meta.clientCol.index).trim();
            const invVal = getCellVal(row, meta.invCol.index).trim();
            const refVal = getCellVal(row, meta.refNoColIdx).trim();
            const noVal = tabIdx === 1 ? getCellVal(row, meta.noCol.index).trim() : '';

            const lowerInv = invVal.toLowerCase();
            const lowerClient = clientVal.toLowerCase();
            const lowerNo = noVal.toLowerCase();

            if (tabIdx === 0) {
                if (lowerClient === 'client' || lowerInv === 'invoice_no' || lowerInv === 'invoice' || lowerInv === 'invoice no' || lowerInv === 'inv no') {
                    continue;
                }
            } else {
                if (lowerNo === 'n.o' || lowerNo === 'no' || lowerInv === 'invoice no' || lowerInv === 'invoice_no' || lowerInv === 'inv no' || lowerClient === 'client name') {
                    continue;
                }
            }

            if (!clientVal && !invVal && !refVal) continue;

            validRows.push({
                originalRowIndex: i + 1,
                row,
                invVal
            });
        }

        for (let i = 0; i < rows.length; i++) {
            const row = rows[i];
            if (!row || row.length === 0) continue;

            const clientVal = getCellVal(row, meta.clientCol.index).trim();
            const invVal = getCellVal(row, meta.invCol.index).trim();
            const refVal = getCellVal(row, meta.refNoColIdx).trim();
            const noVal = tabIdx === 1 ? getCellVal(row, meta.noCol.index).trim() : '';

            const lowerInv = invVal.toLowerCase();
            const lowerClient = clientVal.toLowerCase();
            const lowerNo = noVal.toLowerCase();

            if (tabIdx === 0) {
                if (lowerClient === 'client' || lowerInv === 'invoice_no' || lowerInv === 'invoice' || lowerInv === 'invoice no' || lowerInv === 'inv no') continue;
                if (!clientVal && !invVal && !refVal) continue;
            } else {
                if (lowerNo === 'n.o' || lowerNo === 'no' || lowerInv === 'invoice no' || lowerInv === 'invoice_no' || lowerInv === 'inv no' || lowerClient === 'client name') continue;
                if (!invVal && !refVal) continue;
            }

            if (!invVal) continue;

            const refBg = getCellColor(row, meta.refNoColIdx);
            const crossRaw = getCellVal(row, meta.crossColIdx);
            const crossFormatted = formatDateIfSerial(crossRaw);
            const crossBg = getCellColor(row, meta.crossColIdx);

            if (isRedColor(refBg)) {
                redInvoices.push(invVal);
            } else {
                const isCrossingToday =
                    (crossFormatted && crossFormatted.toLowerCase() === todayStr.toLowerCase()) ||
                    isSameDateAsToday(crossRaw) ||
                    isGreenColor(crossBg);

                if (isCrossingToday) {
                    crossTodayInvoices.push(invVal);
                } else if (!crossFormatted.trim()) {
                    undecidedInvoices.push(invVal);
                }
            }
        }

        const uniqueRed = [];
        redInvoices.forEach(inv => {
            if (!uniqueRed.includes(inv)) uniqueRed.push(inv);
        });

        const uniqueUndecided = [];
        undecidedInvoices.forEach(inv => {
            if (!uniqueUndecided.includes(inv) && !uniqueRed.includes(inv)) {
                uniqueUndecided.push(inv);
            }
        });

        const uniqueToday = [];
        crossTodayInvoices.forEach(inv => {
            if (!uniqueToday.includes(inv)) uniqueToday.push(inv);
        });

        return {
            ...meta,
            validRows,
            uniqueRed,
            uniqueUndecided,
            uniqueToday
        };
    }

    function setAlertDrawer(drawerType) {
        const current = activeDrawer[currentTabIndex];
        let next = current === drawerType ? 0 : drawerType;

        const redCount = parseInt(kpiRedCount.textContent || '0', 10);
        const undecidedCount = parseInt(kpiUndecidedCount.textContent || '0', 10);
        const todayCount = parseInt(kpiTodayCount.textContent || '0', 10);

        if (next === 1 && redCount === 0) next = 0;
        if (next === 2 && undecidedCount === 0) next = 0;
        if (next === 3 && todayCount === 0) next = 0;

        activeDrawer[currentTabIndex] = next;
        updateDrawerVisibilityUI(redCount, undecidedCount, todayCount);
    }

    function updateDrawerVisibilityUI(redCount, undecidedCount, todayCount) {
        const d = activeDrawer[currentTabIndex];
        alertDrawerRed.classList.toggle('hidden', d !== 1 || redCount === 0);
        alertDrawerAmber.classList.toggle('hidden', d !== 2 || undecidedCount === 0);
        alertDrawerGreen.classList.toggle('hidden', d !== 3 || todayCount === 0);

        kpiRedCard.classList.toggle('kpi-active', d === 1 && redCount > 0);
        kpiUndecidedCard.classList.toggle('kpi-active', d === 2 && undecidedCount > 0);
        kpiTodayCard.classList.toggle('kpi-active', d === 3 && todayCount > 0);

        const updateChevron = (el, count, active) => {
            if (!el) return;
            el.classList.toggle('hidden', count === 0);
            el.innerHTML = count > 0 ? (active ? ICONS.chevronUp : ICONS.chevronDown) : '';
        };
        updateChevron(kpiRedChevron, redCount, d === 1);
        updateChevron(kpiUndecidedChevron, undecidedCount, d === 2);
        updateChevron(kpiTodayChevron, todayCount, d === 3);
    }

    function renderKpisAndDrawers(analysis) {
        const total = analysis.validRows.length;
        const redCount = analysis.uniqueRed.length;
        const undecidedCount = analysis.uniqueUndecided.length;
        const todayCount = analysis.uniqueToday.length;

        kpiTotalCount.textContent = String(total);
        kpiRedCount.textContent = String(redCount);
        kpiUndecidedCount.textContent = String(undecidedCount);
        kpiTodayCount.textContent = String(todayCount);

        kpiRedCard.classList.toggle('kpi-muted', redCount === 0);
        kpiUndecidedCard.classList.toggle('kpi-muted', undecidedCount === 0);
        kpiTodayCard.classList.toggle('kpi-muted', todayCount === 0);

        const populateDrawerPills = (container, list, badgeClass) => {
            container.innerHTML = '';
            list.forEach(invNo => {
                const btn = document.createElement('button');
                btn.type = 'button';
                btn.className = badgeClass;
                btn.textContent = invNo;
                btn.addEventListener('click', () => {
                    if (searchInput.value === invNo) {
                        searchInput.value = '';
                    } else {
                        searchInput.value = invNo;
                        tableCard.scrollIntoView({ behavior: 'smooth', block: 'start' });
                    }
                    syncSearchClearBtn();
                    renderActiveTab();
                });
                container.appendChild(btn);
            });
        };

        redDrawerLabel.textContent = `${redCount} red invoice(s) yet to cross border — tap any invoice pill to filter`;
        populateDrawerPills(redInvoiceBadges, analysis.uniqueRed, 'badge-pill-red');

        undecidedDrawerLabel.textContent = `${undecidedCount} invoice(s) with blank crossing date — tap any invoice pill to filter`;
        populateDrawerPills(undecidedInvoiceBadges, analysis.uniqueUndecided, 'badge-pill-amber');

        todayDrawerLabel.textContent = `${todayCount} invoice(s) crossing today — tap any invoice pill to filter`;
        populateDrawerPills(greenInvoiceBadges, analysis.uniqueToday, 'badge-pill-green');

        const curD = activeDrawer[currentTabIndex];
        if ((curD === 1 && redCount === 0) || (curD === 2 && undecidedCount === 0) || (curD === 3 && todayCount === 0)) {
            activeDrawer[currentTabIndex] = 0;
        }
        updateDrawerVisibilityUI(redCount, undecidedCount, todayCount);
    }

    kpiTotalCard.addEventListener('click', () => {
        searchInput.value = '';
        syncSearchClearBtn();
        activeDrawer[currentTabIndex] = 0;
        renderActiveTab();
    });
    kpiRedCard.addEventListener('click', () => setAlertDrawer(1));
    kpiUndecidedCard.addEventListener('click', () => setAlertDrawer(2));
    kpiTodayCard.addEventListener('click', () => setAlertDrawer(3));

    closeRedDrawerBtn.addEventListener('click', () => setAlertDrawer(0));
    closeAmberDrawerBtn.addEventListener('click', () => setAlertDrawer(0));
    closeGreenDrawerBtn.addEventListener('click', () => setAlertDrawer(0));

    // =========================================================================
    // Search & Sorting
    // =========================================================================
    function syncSearchClearBtn() {
        if (!clearSearchInputBtn) return;
        clearSearchInputBtn.classList.toggle('hidden', searchInput.value.trim().length === 0);
    }

    if (clearSearchInputBtn) {
        clearSearchInputBtn.addEventListener('click', () => {
            searchInput.value = '';
            syncSearchClearBtn();
            renderActiveTab();
        });
    }

    searchInput.addEventListener('input', () => {
        syncSearchClearBtn();
        renderActiveTab();
    });

    function getSortValue(rowObj, colIdx, colName) {
        const raw = getCellVal(rowObj.row, colIdx).trim();
        if (colName === 'INV DAT') {
            const formatted = formatDateIfSerial(raw);
            const d = parseFlexibleDate(formatted);
            return d ? d.getTime() : formatted.toLowerCase();
        }
        if (colName === 'N.O' || colName.includes('GROSS') || colName.includes('AMOUNT')) {
            const cleaned = raw.replace(/,/g, '');
            const num = parseFloat(cleaned);
            if (!isNaN(num) && /^-?\d+(\.\d+)?$/.test(cleaned)) {
                return num;
            }
        }
        return raw.toLowerCase();
    }

    function toggleColumnSort(colIdx) {
        const state = sortState[currentTabIndex];
        if (state.col !== colIdx) {
            state.col = colIdx;
            state.dir = 'asc';
        } else if (state.dir === 'asc') {
            state.dir = 'desc';
        } else {
            state.col = -1;
            state.dir = 'none';
        }
        renderActiveTab();
    }

    // =========================================================================
    // Table Rendering (Status Pills, Soft Tints, Action Buttons)
    // =========================================================================
    function createStatusPillElement(text, variantClass) {
        const span = document.createElement('span');
        span.className = `status-pill ${variantClass}`;
        const dot = document.createElement('span');
        dot.className = 'status-dot';
        const txt = document.createElement('span');
        txt.textContent = text;
        span.appendChild(dot);
        span.appendChild(txt);
        return span;
    }

    function renderActiveTab() {
        updateTabNavCounts();
        tableHeader.innerHTML = '';
        tableBody.innerHTML = '';

        const tab = TABS_CONFIG[currentTabIndex];
        const rows = tabData[currentTabIndex];

        if (!rows || rows.length === 0) {
            kpiTotalCount.textContent = '0';
            kpiRedCount.textContent = '0';
            kpiUndecidedCount.textContent = '0';
            kpiTodayCount.textContent = '0';
            kpiRedCard.classList.add('kpi-muted');
            kpiUndecidedCard.classList.add('kpi-muted');
            kpiTodayCard.classList.add('kpi-muted');
            activeDrawer[currentTabIndex] = 0;
            updateDrawerVisibilityUI(0, 0, 0);
            rowCountPill.textContent = '0 rows';

            const tr = document.createElement('tr');
            const td = document.createElement('td');
            td.colSpan = 10;
            td.className = 'empty-table-cell';
            td.innerHTML = `${ICONS.inbox} <span style="margin-left: 6px;">No data loaded for ${tab.tabTitle}. Tap "Sync ${tab.tabTitle}" to load.</span>`;
            tr.appendChild(td);
            tableBody.appendChild(tr);
            return;
        }

        const analysis = analyzeTabRows(currentTabIndex, rows);
        renderKpisAndDrawers(analysis);

        const { colMap, validRows, refNoColIdx, crossColIdx } = analysis;
        const sort = sortState[currentTabIndex];

        colMap.forEach(col => {
            const th = document.createElement('th');
            if (col.name.includes('GROSS') || col.name.includes('AMOUNT')) {
                th.classList.add('col-right');
            }
            const labelSpan = document.createElement('span');
            labelSpan.textContent = col.name;
            th.appendChild(labelSpan);

            if (sort.col === col.index && sort.dir !== 'none') {
                const sortSpan = document.createElement('span');
                sortSpan.className = 'sort-indicator';
                sortSpan.innerHTML = sort.dir === 'asc' ? ICONS.arrowUp : ICONS.arrowDown;
                th.appendChild(sortSpan);
            }

            th.addEventListener('click', () => toggleColumnSort(col.index));
            tableHeader.appendChild(th);
        });

        const actionTh = document.createElement('th');
        actionTh.textContent = tab.actionColTitle;
        actionTh.className = 'col-action';
        tableHeader.appendChild(actionTh);

        const searchTerm = searchInput.value.toLowerCase().trim();
        let displayRows = validRows.filter(item => {
            if (!searchTerm) return true;
            return item.row.some(cell => String(cell?.[0] ?? '').toLowerCase().includes(searchTerm));
        });

        if (sort.col !== -1 && sort.dir !== 'none') {
            const targetColObj = colMap.find(c => c.index === sort.col);
            const colName = targetColObj ? targetColObj.name : '';
            const mult = sort.dir === 'asc' ? 1 : -1;
            displayRows = [...displayRows].sort((a, b) => {
                const va = getSortValue(a, sort.col, colName);
                const vb = getSortValue(b, sort.col, colName);
                if (typeof va === 'number' && typeof vb === 'number') {
                    return (va - vb) * mult;
                }
                return String(va).localeCompare(String(vb)) * mult;
            });
        }

        const totalValid = validRows.length;
        const visibleCount = displayRows.length;
        rowCountPill.textContent = visibleCount === totalValid
            ? `${totalValid} rows`
            : `${visibleCount} of ${totalValid} rows`;

        if (displayRows.length === 0) {
            const tr = document.createElement('tr');
            const td = document.createElement('td');
            td.colSpan = colMap.length + 1;
            td.className = 'empty-table-cell';
            td.textContent = 'No matching shipments found.';
            tr.appendChild(td);
            tableBody.appendChild(tr);
            return;
        }

        const todayStr = formatDateDDMMMYYYY(new Date());
        const fragment = document.createDocumentFragment();

        displayRows.forEach(item => {
            const { originalRowIndex, row, invVal } = item;
            const tr = document.createElement('tr');

            const refBg = getCellColor(row, refNoColIdx);
            if (!isGreenColor(refBg)) {
                tr.classList.add('mobile-unpassed-row');
            }

            colMap.forEach(col => {
                const td = document.createElement('td');
                td.setAttribute('data-label', col.name);

                let rawVal = getCellVal(row, col.index).trim();
                if (col.name === 'INV DAT') {
                    rawVal = formatDateIfSerial(rawVal);
                }

                const cellColor = getCellColor(row, col.index);
                const hasRed = isRedColor(cellColor);
                const hasGreen = isGreenColor(cellColor);
                const hasYellow = isYellowColor(cellColor);

                if (col.name === 'CLIENT') td.classList.add('cell-client');
                else if (col.name === 'INV NO' || col.name === 'REF NO') td.classList.add('cell-emphasis');
                else if (col.name === 'N.O' || col.name === 'INV DAT') td.classList.add('cell-muted');
                else if (col.name.includes('GROSS') || col.name.includes('AMOUNT')) td.classList.add('cell-right');

                if (rawVal && (hasRed || hasGreen || hasYellow)) {
                    const pillClass = hasRed ? 'status-pill-red' : (hasGreen ? 'status-pill-green' : 'status-pill-amber');
                    td.appendChild(createStatusPillElement(rawVal, pillClass));
                } else {
                    td.textContent = rawVal;
                    if (cellColor && !hasRed && !hasGreen && !hasYellow) {
                        const rgb = parseHexColor(cellColor);
                        if (rgb) {
                            const alpha = isDarkMode ? 0.25 : 0.42;
                            td.style.backgroundColor = `rgba(${rgb.r}, ${rgb.g}, ${rgb.b}, ${alpha})`;
                        }
                    }
                }

                if (!rawVal && !cellColor) {
                    td.classList.add('empty-cell');
                }
                tr.appendChild(td);
            });

            const actionTd = document.createElement('td');
            actionTd.className = 'action-cell';
            actionTd.setAttribute('data-label', tab.actionColTitle);

            const crossRaw = getCellVal(row, crossColIdx).trim();
            const crossFormatted = formatDateIfSerial(crossRaw);
            const crossBg = getCellColor(row, crossColIdx);

            const btnGroup = document.createElement('div');
            btnGroup.className = 'action-btn-group';

            if (isEditMode) {
                const primaryBtn = document.createElement('button');
                primaryBtn.type = 'button';
                if (crossFormatted) {
                    primaryBtn.className = 'btn-cell-revise';
                    primaryBtn.textContent = `Revise ${crossFormatted}`;
                    primaryBtn.title = `Revise crossing date (${crossFormatted})`;
                } else {
                    primaryBtn.className = 'btn-cell-cross';
                    primaryBtn.textContent = 'Cross';
                    primaryBtn.title = 'Commit crossing date';
                }
                primaryBtn.addEventListener('click', (e) => {
                    e.stopPropagation();
                    openCrossModal(currentTabIndex, originalRowIndex, invVal, crossFormatted);
                });
                btnGroup.appendChild(primaryBtn);

                if (tab.allowContainerDelete && invVal) {
                    const clearBtn = document.createElement('button');
                    clearBtn.type = 'button';
                    clearBtn.className = 'btn-cell-clear';
                    clearBtn.title = `Delete container records for ${invVal}`;
                    clearBtn.innerHTML = ICONS.trash;
                    clearBtn.addEventListener('click', (e) => {
                        e.stopPropagation();
                        deleteContainerRow(invVal, clearBtn);
                    });
                    btnGroup.appendChild(clearBtn);
                }
            } else if (crossFormatted) {
                const isToday = crossFormatted.toLowerCase() === todayStr.toLowerCase() || isSameDateAsToday(crossRaw);
                let pillClass = 'status-pill-slate';
                if (isRedColor(crossBg)) pillClass = 'status-pill-red';
                else if (isGreenColor(crossBg) || isToday) pillClass = 'status-pill-green';
                else if (isYellowColor(crossBg)) pillClass = 'status-pill-amber';
                btnGroup.appendChild(createStatusPillElement(crossFormatted, pillClass));
            } else {
                const crossBtn = document.createElement('button');
                crossBtn.type = 'button';
                crossBtn.className = 'btn-cell-cross';
                crossBtn.textContent = 'Cross';
                crossBtn.addEventListener('click', (e) => {
                    e.stopPropagation();
                    openCrossModal(currentTabIndex, originalRowIndex, invVal, '');
                });
                btnGroup.appendChild(crossBtn);
            }

            actionTd.appendChild(btnGroup);
            tr.appendChild(actionTd);
            fragment.appendChild(tr);
        });

        tableBody.appendChild(fragment);
    }

    // =========================================================================
    // Cross / Revise Date Modal (Native HTML5 Date Input)
    // =========================================================================
    function updateCrossDatePreview() {
        if (!crossDatePreview) return;
        const parsed = fromInputDateISO(crossDateInput.value);
        crossDatePreview.textContent = parsed ? formatDateDDMMMYYYY(parsed) : '—';
    }

    if (crossDateInput) {
        crossDateInput.addEventListener('input', updateCrossDatePreview);
        crossDateInput.addEventListener('change', updateCrossDatePreview);
    }

    function openCrossModal(tabIdx, originalRowIndex, invoiceId, currentVal) {
        const tab = TABS_CONFIG[tabIdx];
        pendingCrossContext = { tabIdx, originalRowIndex, invoiceId, currentVal };

        crossModalTitle.textContent = currentVal ? 'Revise Border Crossing Date' : 'Commit Border Crossing Date';
        crossModalSubtitle.textContent = `Invoice ${invoiceId || 'N/A'}  ·  ${tab.tabTitle}`;

        const initialDate = parseFlexibleDate(currentVal) || new Date();
        crossDateInput.value = toInputDateISO(initialDate);
        updateCrossDatePreview();

        crossDateModal.classList.remove('hidden');
    }

    function closeCrossModal() {
        crossDateModal.classList.add('hidden');
        pendingCrossContext = null;
    }

    function setQuickDateOffset(days) {
        const d = new Date();
        d.setDate(d.getDate() + days);
        crossDateInput.value = toInputDateISO(d);
        updateCrossDatePreview();
    }

    quickYesterdayBtn.addEventListener('click', () => setQuickDateOffset(-1));
    quickTodayBtn.addEventListener('click', () => setQuickDateOffset(0));
    quickTomorrowBtn.addEventListener('click', () => setQuickDateOffset(1));
    crossCancelBtn.addEventListener('click', closeCrossModal);
    crossDateModal.addEventListener('click', (e) => {
        if (e.target === crossDateModal) closeCrossModal();
    });

    crossConfirmBtn.addEventListener('click', async () => {
        if (!pendingCrossContext) return;
        if (navigator.onLine === false) {
            alert('You are currently offline. Connect to the internet to update Google Sheets.');
            return;
        }
        const { tabIdx, originalRowIndex, invoiceId } = pendingCrossContext;
        const tab = TABS_CONFIG[tabIdx];
        const parsed = fromInputDateISO(crossDateInput.value);
        const selectedDate = parsed ? formatDateDDMMMYYYY(parsed) : '';

        if (!selectedDate) {
            alert('Please select a date first.');
            return;
        }

        const spreadsheetId = spreadsheetIdInput.value.trim();
        if (!spreadsheetId || !serviceAccountInput.value.trim()) {
            alert('Please provide Spreadsheet ID and Service Account JSON in Settings.');
            return;
        }

        if (!confirm(`Are you sure you want to mark Invoice "${invoiceId}" as crossed border on ${selectedDate}?`)) {
            return;
        }

        try {
            crossConfirmBtn.disabled = true;
            crossConfirmBtn.textContent = 'Saving...';

            const sa = getServiceAccount();
            const sheetRef = tab.sheetName.includes(' ') ? `'${tab.sheetName}'` : tab.sheetName;
            const range = `${sheetRef}!${tab.crossColLetter}${originalRowIndex}`;
            const url = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}/values/${encodeURIComponent(range)}?valueInputOption=USER_ENTERED`;

            log(`Committing border crossing date ${selectedDate} for Invoice ${invoiceId} in ${tab.sheetName} (Row ${originalRowIndex})...`);
            const resp = await authorizedFetch(url, {
                method: 'PUT',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ values: [[selectedDate]] })
            }, sa);

            if (!resp.ok) {
                const error = await resp.json().catch(() => ({}));
                throw new Error(`Google Sheets Update error: ${error.error?.message || resp.statusText}`);
            }

            const rows = tabData[tabIdx];
            const row = rows[originalRowIndex - 1];
            if (row) {
                while (row.length <= tab.crossColIndex) {
                    row.push(['', '']);
                }
                row[tab.crossColIndex][0] = selectedDate;
                saveTabCache(tabIdx);
            }

            log(`Successfully committed date ${selectedDate} for Invoice ${invoiceId} on ${tab.tabTitle}.`);
            closeCrossModal();
            renderActiveTab();
        } catch (err) {
            log(`ERROR committing cross date: ${err.message}`);
            alert(`Failed to commit date: ${err.message}`);
        } finally {
            crossConfirmBtn.disabled = false;
            crossConfirmBtn.textContent = 'Confirm Date';
        }
    });

    // =========================================================================
    // Container Deletion / Clear Feature from CONTAINER sheet
    // =========================================================================
    async function deleteContainerRow(invoiceId, btnEl) {
        if (navigator.onLine === false) {
            alert('You are currently offline. Connect to the internet to delete records.');
            return;
        }
        const spreadsheetId = spreadsheetIdInput.value.trim();
        if (!spreadsheetId || !serviceAccountInput.value.trim()) {
            alert('Please provide Spreadsheet ID and Service Account JSON in Settings.');
            return;
        }
        if (!invoiceId || !invoiceId.trim()) {
            alert('No Invoice ID found to delete container rows.');
            return;
        }

        if (!confirm(`Are you sure you want to delete all container records for Invoice "${invoiceId}" from the CONTAINER sheet?`)) {
            return;
        }

        try {
            if (btnEl) {
                btnEl.disabled = true;
                btnEl.innerHTML = ICONS.spinner;
            }

            const sa = getServiceAccount();
            log(`Locating container records for Invoice "${invoiceId}"...`);

            const metaUrl = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}?fields=sheets(properties(sheetId,title))`;
            const metaResp = await authorizedFetch(metaUrl, {}, sa);
            if (!metaResp.ok) {
                const error = await metaResp.json().catch(() => ({}));
                throw new Error(`Failed to fetch sheet metadata: ${error.error?.message || metaResp.statusText}`);
            }
            const metaData = await metaResp.json();
            const containerSheet = (metaData.sheets || []).find(s => s.properties?.title === 'CONTAINER');
            if (!containerSheet) {
                throw new Error('Sheet "CONTAINER" was not found in this spreadsheet.');
            }
            const containerSheetId = containerSheet.properties.sheetId;

            const valuesUrl = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}/values/CONTAINER!B:B`;
            const valuesResp = await authorizedFetch(valuesUrl, {}, sa);
            if (!valuesResp.ok) {
                const error = await valuesResp.json().catch(() => ({}));
                throw new Error(`Failed to fetch CONTAINER sheet rows: ${error.error?.message || valuesResp.statusText}`);
            }
            const valuesData = await valuesResp.json();
            const rows = valuesData.values || [];

            const matchingIndices = [];
            const normalizedTarget = invoiceId.trim().toUpperCase();
            rows.forEach((row, idx) => {
                const cellVal = String(row[0] ?? '').trim().toUpperCase();
                if (cellVal === normalizedTarget) {
                    matchingIndices.push(idx);
                }
            });

            if (matchingIndices.length === 0) {
                log(`No matching records found for Invoice "${invoiceId}" in CONTAINER sheet.`);
                alert(`No container records found for Invoice "${invoiceId}" in CONTAINER sheet.`);
                return;
            }

            matchingIndices.sort((a, b) => b - a);
            log(`Found ${matchingIndices.length} row(s) for Invoice "${invoiceId}". Deleting from CONTAINER sheet...`);

            const requests = matchingIndices.map(rowIdx => ({
                deleteDimension: {
                    range: {
                        sheetId: containerSheetId,
                        dimension: 'ROWS',
                        startIndex: rowIdx,
                        endIndex: rowIdx + 1
                    }
                }
            }));

            const batchUrl = `https://sheets.googleapis.com/v4/spreadsheets/${spreadsheetId}:batchUpdate`;
            const batchResp = await authorizedFetch(batchUrl, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ requests })
            }, sa);

            if (!batchResp.ok) {
                const error = await batchResp.json().catch(() => ({}));
                throw new Error(`Batch delete failed: ${error.error?.message || batchResp.statusText}`);
            }

            log(`Successfully deleted ${matchingIndices.length} container row(s) for Invoice "${invoiceId}" from CONTAINER sheet.`);
            alert(`Successfully deleted ${matchingIndices.length} container row(s) for Invoice "${invoiceId}".`);
            await syncTab(currentTabIndex);
        } catch (err) {
            log(`ERROR deleting container rows: ${err.message}`);
            alert(`Error deleting container rows: ${err.message}`);
        } finally {
            if (btnEl) {
                btnEl.disabled = false;
                btnEl.innerHTML = ICONS.trash;
            }
        }
    }

    // =========================================================================
    // Keyboard Shortcuts (Desktop / External Keyboard Support)
    // =========================================================================
    document.addEventListener('keydown', (e) => {
        const key = e.key;
        const lower = key.toLowerCase();
        const mod = e.ctrlKey || e.metaKey;

        if (key === 'F5') {
            e.preventDefault();
            syncTab(currentTabIndex);
            return;
        }
        if (key === 'F1') {
            e.preventDefault();
            shortcutsModal.classList.toggle('hidden');
            return;
        }
        if (mod && lower === 'r') {
            e.preventDefault();
            if (e.shiftKey) syncBothTabs();
            else syncTab(currentTabIndex);
            return;
        }
        if (mod && lower === 'o') {
            e.preventDefault();
            const opened = togglePanel(aiEntryCard, toggleAiEntryBtn);
            if (opened && invoiceIdsInput) invoiceIdsInput.focus();
            return;
        }
        if (mod && key === '1') {
            e.preventDefault();
            switchTab(0);
            return;
        }
        if (mod && key === '2') {
            e.preventDefault();
            switchTab(1);
            return;
        }
        if (mod && lower === 'f') {
            e.preventDefault();
            searchInput.focus();
            searchInput.select();
            return;
        }
        if (mod && lower === 'e') {
            e.preventDefault();
            setEditMode(!isEditMode);
            return;
        }
        if (mod && lower === 'l') {
            e.preventDefault();
            togglePanel(logCard, toggleLogBtn);
            return;
        }
        if (mod && key === ',') {
            e.preventDefault();
            togglePanel(settingsContainer, toggleSettingsBtn);
            return;
        }
        if (key === 'Escape') {
            if (!crossDateModal.classList.contains('hidden')) {
                closeCrossModal();
                return;
            }
            if (!shortcutsModal.classList.contains('hidden')) {
                shortcutsModal.classList.add('hidden');
                return;
            }
            if (document.activeElement === searchInput && searchInput.value) {
                searchInput.value = '';
                syncSearchClearBtn();
                renderActiveTab();
                return;
            }
            if (!settingsContainer.classList.contains('hidden')) {
                setPanelVisible(settingsContainer, toggleSettingsBtn, false);
                return;
            }
            if (!aiEntryCard.classList.contains('hidden')) {
                setPanelVisible(aiEntryCard, toggleAiEntryBtn, false);
                return;
            }
            if (!logCard.classList.contains('hidden')) {
                setPanelVisible(logCard, toggleLogBtn, false);
                return;
            }
            if (activeDrawer[currentTabIndex] !== 0) {
                setAlertDrawer(0);
                return;
            }
            if (searchInput.value) {
                searchInput.value = '';
                syncSearchClearBtn();
                renderActiveTab();
            }
        }
    });

    // Initialize on startup
    loadSettings();
});
