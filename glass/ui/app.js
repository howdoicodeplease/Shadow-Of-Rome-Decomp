(() => {
  "use strict";

  const hasTauri = !!window.__TAURI__;
  const invoke = (cmd, args) => window.__TAURI__.core.invoke(cmd, args);
  const $ = (id) => document.getElementById(id);
  const fmt = (n) => (n == null ? "—" : Number(n).toLocaleString("en-US"));
  const hex = (n) => "0x" + Number(n).toString(16);
  const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
  const esc = (s) => String(s ?? "").replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));

  const state = {
    view: "overview",
    mapUnit: null,
    search: "",
    unfinished: false,
    sort: "closest",
    drawer: null,
    snapshot: null,
    lastTotals: "",
    lastAddress: null,
  };

  let lastStamp = null;

  /* ---------------------------------------------------------------- palette */
  const COLORS = { exact: "#37d67a", build: "#4c9aff", asm: "#8b93a7", missing: "#ff5c7a" };

  function blend(a, b, t) {
    const pa = [1, 3, 5].map((i) => parseInt(a.slice(i, i + 2), 16));
    const pb = [1, 3, 5].map((i) => parseInt(b.slice(i, i + 2), 16));
    return "#" + pa.map((v, i) => Math.round(v + (pb[i] - v) * clamp(t, 0, 1)).toString(16).padStart(2, "0")).join("");
  }

  function coverageColor(ratio) {
    return ratio <= 0.5 ? blend("#d73a49", "#d4a72c", ratio / 0.5)
                        : blend("#d4a72c", "#2da44e", (ratio - 0.5) / 0.5);
  }

  /* --------------------------------------------------------------- treemap */
  function treemap(items, x, y, w, h) {
    const list = items.map(([key, value]) => [key, Math.max(1, value)]);
    if (!list.length || w <= 0 || h <= 0) return [];
    if (list.length === 1) return [{ key: list[0][0], x, y, w, h }];
    const total = list.reduce((sum, [, v]) => sum + v, 0);
    let running = 0;
    let split = 1;
    for (let i = 0; i < list.length; i++) {
      running += list[i][1];
      if (running >= total / 2) { split = Math.max(1, i + 1); break; }
    }
    split = clamp(split, 1, list.length - 1);
    const left = list.slice(0, split);
    const right = list.slice(split);
    const leftValue = left.reduce((sum, [, v]) => sum + v, 0);
    if (w >= h) {
      const lw = (w * leftValue) / total;
      return [...treemap(left, x, y, lw, h), ...treemap(right, x + lw, y, w - lw, h)];
    }
    const lh = (h * leftValue) / total;
    return [...treemap(left, x, y, w, lh), ...treemap(right, x, y + lh, w, h - lh)];
  }

  /* ----------------------------------------------------------------- data */
  async function boot() {
    bindChrome();
    let resizeTimer = null;
    window.addEventListener("resize", () => {
      clearTimeout(resizeTimer);
      resizeTimer = setTimeout(() => {
        if (state.view === "map") drawMap();
      }, 140);
    });
    if (!hasTauri) {
      try {
        state.snapshot = await (await fetch("../mock.json")).json();
        renderAll(true);
        setStatus("preview", "preview · no tauri runtime");
      } catch (error) {
        setStatus("stopped", "mock data missing");
      }
      return;
    }
    await refresh(true);
    lastStamp = await invoke("stamp");
    setInterval(async () => {
      try {
        const stamp = await invoke("stamp");
        if (stamp !== lastStamp) await refresh();
      } catch (error) { /* keep the last snapshot */ }
    }, 900);
  }

  async function refresh(force = false) {
    if (hasTauri && !force) {
      const stamp = await invoke("stamp");
      if (stamp === lastStamp) return;
      lastStamp = stamp;
    }
    if (!hasTauri) return;
    state.snapshot = await invoke("snapshot");
    renderAll(false);
  }

  function setStatus(kind, text) {
    const pill = $("statusPill");
    pill.className = "status-pill" + (kind === "running" ? " running" : "");
    pill.querySelector("span").textContent = text;
  }

  function renderAll(animate) {
    const snap = state.snapshot;
    if (!snap) return;
    $("modelName").textContent = snap.worker?.model || "local model";
    const worker = snap.worker || {};
    if (worker.state === "running") {
      setStatus("running", `worker live${worker.pid ? " · pid " + worker.pid : ""}`);
    } else if (worker.state === "stopping") {
      setStatus("running", "stopping after attempt");
    } else if (worker.state === "idle") {
      setStatus("stopped", "worker idle");
    } else if (hasTauri) {
      setStatus("stopped", "worker stopped");
    }
    const totalsKey = JSON.stringify(snap.totals);
    const dataChanged = totalsKey !== state.lastTotals;
    state.lastTotals = totalsKey;

    if (dataChanged || animate) {
      renderView(animate);
    } else {
      updateLiveBits();
    }
    if (state.drawer) renderDrawer(state.drawer, false);
  }

  function updateLiveBits() {
    const worker = state.snapshot?.worker || {};
    const running = worker.state === "running";
    const stopping = worker.state === "stopping";
    const stateText = running ? "worker live" : stopping ? "stopping after attempt" : worker.state === "idle" ? "worker idle" : "worker stopped";
    document.querySelectorAll("[data-live=state-pill]").forEach((pill) => {
      pill.classList.toggle("running", running || stopping);
      const label = pill.querySelector("span");
      if (label) label.textContent = stateText;
    });
    document.querySelectorAll("[data-live=hero-symbol]").forEach((el) => {
      el.textContent = running || stopping ? (worker.symbol || "starting…") : worker.symbol ? "last: " + worker.symbol : "nothing running";
    });
    document.querySelectorAll("[data-live=symbol]").forEach((el) => (el.textContent = worker.symbol || "idle"));
    document.querySelectorAll("[data-live=phase]").forEach((el) => (el.textContent = worker.phase || "—"));
    document.querySelectorAll("[data-live=pass]").forEach((el) => (el.textContent = worker.pass ?? "—"));
    document.querySelectorAll("[data-live=attempt]").forEach((el) => (el.textContent = worker.attempt ?? "—"));
    document.querySelectorAll("[data-live=address]").forEach((el) => (el.textContent = worker.address ? hex(worker.address) : "—"));
    document.querySelectorAll("[data-live=queue]").forEach((el) => {
      el.textContent = worker.queue == null ? "—" : `${worker.queue}${worker.queueTotal ? " / " + worker.queueTotal : ""}`;
    });
    document.querySelectorAll("[data-live=log]").forEach((el) => {
      if (!worker.log || el.textContent === worker.log) return;
      const atBottom = el.scrollHeight - el.scrollTop - el.clientHeight < 40;
      el.textContent = worker.log;
      if (atBottom) el.scrollTop = el.scrollHeight;
    });
    if (state.view === "map") updatePulse();
  }

  /* ---------------------------------------------------------------- views */
  function renderView(animate) {
    const view = $("view");
    const snap = state.snapshot;
    if (!snap) return;
    const classes = ["view"];
    if (state.view === "overview") classes.push("overview");
    if (state.view === "map") classes.push("map-view");
    if (state.view === "worker") classes.push("worker-view");
    if (animate) classes.push("reveal");
    view.className = classes.join(" ");
    if (state.view === "overview") view.innerHTML = overviewHtml(snap);
    else if (state.view === "files") view.innerHTML = filesHtml(snap);
    else if (state.view === "map") { view.innerHTML = mapHtml(snap); drawMap(); }
    else view.innerHTML = workerHtml(snap);
    bindView();
    if (state.view === "overview") animateOverview();
    if (state.view === "map") updatePulse();
  }

  function overviewHtml(snap) {
    const t = snap.totals;
    const functionRatio = t.functions ? t.verified / t.functions : 0;
    const byteRatio = t.bytes ? t.verifiedBytes / t.bytes : 0;
    const circumference = 2 * Math.PI * 72;
    const closest = closestUnits(snap, 7);
    const exactBig = largestFunctions(snap, "exact", 7);
    const leftBig = largestFunctions(snap, "left", 7);
    const asmOnly = snap.units.reduce((sum, unit) => sum + unit.asm, 0);
    const worker = snap.worker || {};
    const workerLive = worker.state === "running" || worker.state === "stopping";
    const workerState = workerLive ? "worker live" : worker.state === "idle" ? "worker idle" : "worker stopped";
    return `
      <div class="hero stagger">
        <div class="hero-card glass">
          <div class="ring-wrap">
            <svg viewBox="0 0 168 168">
              <defs><linearGradient id="ringGrad" x1="0" y1="0" x2="1" y2="1">
                <stop stop-color="#8b6cff"/><stop offset=".55" stop-color="#4cc9f0"/><stop offset="1" stop-color="#37d67a"/>
              </linearGradient></defs>
              <circle class="ring-bg" cx="84" cy="84" r="72"/>
              <circle class="ring-fg" cx="84" cy="84" r="72"
                stroke-dasharray="${circumference.toFixed(1)}"
                stroke-dashoffset="${(circumference * (1 - functionRatio)).toFixed(1)}"/>
            </svg>
            <div class="ring-center"><b data-count="${t.verified}">0</b><span>FUNCTIONS EXACT</span></div>
          </div>
          <div class="hero-copy">
            <h1>Recovery, in glass.</h1>
            <p>Every tile, byte and build of the Shadow of Rome decompilation — live from the compiler gate.</p>
            <div class="big"><b data-count="${t.verified}">0</b><span>of ${fmt(t.functions)} functions byte-exact · ${(functionRatio * 100).toFixed(2)}%</span></div>
            <div class="meter"><i data-meter="${(byteRatio * 100).toFixed(2)}" style="width:0%"></i></div>
            <div class="worker-meta"><span>bytes <b>${(byteRatio * 100).toFixed(2)}%</b></span><span>builds <b>${fmt(t.builds)}</b></span><span>asm-only <b>${fmt(asmOnly)}</b></span><span>uncovered <b>${fmt(t.missing)}</b></span></div>
            <div class="worker-line" style="margin-top:18px">
              <span class="status-pill ${workerLive ? "running" : ""}" style="margin:0" data-live="state-pill"><i></i><span>${workerState}</span></span>
              <span class="worker-sym" data-live="hero-symbol" style="font-size:13px">${esc(worker.state === "running" || worker.state === "stopping" ? (worker.symbol || "starting…") : worker.symbol ? "last: " + worker.symbol : "nothing running")}</span>
            </div>
          </div>
        </div>
        <div class="stats">
          ${statCard("verified", t.verified, "byte-exact C", "green")}
          ${statCard("builds", t.builds, "compiling non-exact", "blue")}
          ${statCard("uncovered", t.missing, "no C, build or asm", "red")}
          ${statCard("combined", t.combined, "C + assembly", "violet")}
        </div>
      </div>
      <div class="grid-two">
        <div class="panel glass">
          <div class="panel-head"><h2>PROGRESS BY SIZE</h2><span class="sub">verified bytes vs remaining</span></div>
          <div id="bands">${bandsHtml(snap)}</div>
        </div>
        <div class="panel glass">
          <div class="panel-head"><h2>CLOSEST FILES</h2><span class="sub">fewest functions left</span></div>
          <div>${closest.map((unit) => fileMini(unit)).join("")}</div>
        </div>
      </div>
      <div class="grid-two third">
        <div class="panel glass">
          <div class="panel-head"><h2>LARGEST EXACT FUNCTIONS</h2><span class="sub">heaviest byte-identical recoveries</span></div>
          <div>${exactBig.map((fn) => bigFn(fn)).join("")}</div>
        </div>
        <div class="panel glass">
          <div class="panel-head"><h2>LARGEST REMAINING</h2><span class="sub">largest without byte-exact C</span></div>
          <div>${leftBig.map((fn) => bigFn(fn)).join("")}</div>
        </div>
      </div>`;
  }

  function allFunctions(snap) {
    const rows = [];
    for (const unit of snap.units) {
      for (const fn of unit.functions) rows.push({ ...fn, unit: unit.name });
    }
    return rows;
  }

  function largestFunctions(snap, which, count) {
    const rows = allFunctions(snap).filter((fn) => (which === "exact" ? fn.kind === "exact" : fn.kind !== "exact"));
    rows.sort((a, b) => (b.size - a.size) || (a.address - b.address));
    return rows.slice(0, count);
  }

  function closestUnits(snap, count) {
    const started = snap.units.filter((unit) => unit.exact > 0 && unit.exact < unit.total);
    started.sort((a, b) => ((a.total - a.exact) - (b.total - b.exact)) || (a.bytesLeft - b.bytesLeft) || a.name.localeCompare(b.name));
    const rest = snap.units.filter((unit) => unit.exact === 0);
    rest.sort((a, b) => ((a.total - a.exact) - (b.total - b.exact)) || (a.bytesLeft - b.bytesLeft) || a.name.localeCompare(b.name));
    return [...started, ...rest].slice(0, count);
  }

  function bigFn(fn) {
    return `<div class="big-fn" data-unit="${esc(fn.unit)}" data-fn="${fn.address}">
      <span class="addr">${hex(fn.address)}</span>
      <span class="fn-name">${esc(fn.name || "?")}</span>
      <span class="pill ${fn.kind}">${fn.kind}</span>
      <span class="size">${fmt(fn.size)} B</span>
    </div>`;
  }

  function statCard(label, value, hint, tone) {
    return `<div class="stat glass ${tone}">
      <div class="label">${label.toUpperCase()}</div>
      <div class="value" data-count="${value}">0</div>
      <div class="hint">${hint}</div>
    </div>`;
  }

  function bandsHtml(snap) {
    const bands = [[0, 100], [101, 300], [301, 600], [601, 1000], [1001, 2000], [2001, Infinity]];
    const rows = bands.map(([lo, hi]) => ({ lo, hi, done: 0, total: 0, count: 0 }));
    for (const unit of snap.units) {
      for (const fn of unit.functions) {
        const row = rows.find((band) => fn.size >= band.lo && fn.size <= band.hi);
        if (!row) continue;
        row.total += fn.size;
        row.count += 1;
        if (fn.kind === "exact") row.done += fn.size;
      }
    }
    return rows.map((row) => {
      const ratio = row.total ? row.done / row.total : 0;
      const label = row.hi === Infinity ? "2001+" : `${row.lo}–${row.hi}`;
      return `<div class="band-row">
        <span class="name">${label} B</span>
        <span class="track"><i class="done" style="width:${(ratio * 100).toFixed(1)}%"></i><i class="left" style="width:${((1 - ratio) * 100).toFixed(1)}%"></i></span>
        <span class="count">${(ratio * 100).toFixed(1)}% · ${fmt(row.count)}</span>
      </div>`;
    }).join("");
  }

  function fileMini(unit) {
    const ratio = unit.total ? unit.exact / unit.total : 0;
    return `<div class="file-mini" data-unit="${esc(unit.name)}">
      <span class="dot" style="background:${coverageColor(ratio)}"></span>
      <span class="fname">${esc(unit.name)}</span>
      <span class="bar"><i style="width:${(ratio * 100).toFixed(1)}%"></i></span>
      <span class="fmeta">${unit.exact}/${unit.total} · ${unit.total - unit.exact} not exact</span>
    </div>`;
  }

  function filesHtml(snap) {
    return `<div class="toolbar glass">
      <label class="search">
        <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="#8d97b5" stroke-width="2"><circle cx="11" cy="11" r="7"/><path d="m20 20-3.5-3.5"/></svg>
        <input id="fileSearch" placeholder="Search translation units…" value="${esc(state.search)}"/>
      </label>
      <button class="chip ${state.unfinished ? "on" : ""}" id="fileUnfinished">Unfinished only</button>
      <select class="chip" id="fileSort">
        <option value="closest" ${state.sort === "closest" ? "selected" : ""}>Closest to done</option>
        <option value="work" ${state.sort === "work" ? "selected" : ""}>Most work left</option>
        <option value="name" ${state.sort === "name" ? "selected" : ""}>Name</option>
      </select>
      <span class="sub" id="fileCount"></span>
    </div>
    <table class="table">
      <thead><tr><th>Translation unit</th><th class="num">Functions</th><th class="num">Exact</th><th class="num">Builds</th><th class="num">Near</th><th class="num">Uncovered</th><th>Exact</th><th class="num">Bytes left</th></tr></thead>
      <tbody id="fileBody"></tbody>
    </table>`;
  }

  function fileRows(snap) {
    let rows = snap.units.filter((unit) => unit.total);
    if (state.unfinished) rows = rows.filter((unit) => unit.exact < unit.total);
    if (state.search) {
      const query = state.search.toLowerCase();
      rows = rows.filter((unit) => unit.name.toLowerCase().includes(query));
    }
    rows = rows.slice().sort((a, b) => {
      if (state.sort === "closest") {
        if ((a.exact === a.total) !== (b.exact === b.total)) return a.exact === a.total ? 1 : -1;
        if ((a.exact > 0) !== (b.exact > 0)) return a.exact > 0 ? -1 : 1;
        return ((a.total - a.exact) - (b.total - b.exact)) || (a.bytesLeft - b.bytesLeft) || a.name.localeCompare(b.name);
      }
      if (state.sort === "work") return b.bytesLeft - a.bytesLeft;
      return a.name.localeCompare(b.name);
    });
    return rows;
  }

  function renderFileBody() {
    const snap = state.snapshot;
    if (!snap) return;
    const rows = fileRows(snap);
    const body = $("fileBody");
    if (!body) return;
    body.innerHTML = rows.map((unit) => {
      const ratio = unit.total ? unit.exact / unit.total : 0;
      const near = unit.functions.filter((fn) => fn.kind === "build" && fn.words != null && fn.words <= 20).length;
      return `<tr data-unit="${esc(unit.name)}">
        <td class="u">${esc(unit.name)}</td>
        <td class="num">${unit.total}</td>
        <td class="num" style="color:var(--green)">${unit.exact}</td>
        <td class="num" style="color:var(--blue)">${unit.build}</td>
        <td class="num">${near}</td>
        <td class="num" style="color:${unit.missing ? "var(--red)" : "var(--dim)"}">${unit.missing}</td>
        <td><span class="bar"><i style="width:${(ratio * 100).toFixed(1)}%"></i></span></td>
        <td class="num">${fmt(unit.bytesLeft)}</td>
      </tr>`;
    }).join("");
    $("fileCount").textContent = `${rows.length} units`;
  }

  function mapHtml(snap) {
    const drill = state.mapUnit && snap.units.find((unit) => unit.name === state.mapUnit);
    const title = drill ? drill.name : "All translation units";
    const sub = drill
      ? `${drill.total} functions · ${drill.exact} exact · ${drill.build} builds · ${drill.missing} uncovered`
      : `${snap.units.length} units · ${snap.totals.unitsExact} fully exact · sized by bytes`;
    return `<div class="map-wrap glass">
      <div class="map-top">
        <div><div class="map-title">${esc(title)}</div><div class="map-count">${esc(sub)}</div></div>
        <button class="map-back" id="mapBack" ${drill ? "" : "style=display:none"}>← All units</button>
      </div>
      <svg class="map-svg" id="mapSvg" viewBox="0 0 1200 660" preserveAspectRatio="none"></svg>
      <div class="legend">
        <span><i style="background:var(--green)"></i>exact</span>
        <span><i style="background:var(--blue)"></i>compiling build</span>
        <span><i style="background:#8b93a7"></i>assembly</span>
        <span><i style="background:var(--red)"></i>no source</span>
      </div>
    </div>`;
  }

  function drawMap() {
    const snap = state.snapshot;
    const svg = $("mapSvg");
    if (!snap || !svg) return;
    const drill = state.mapUnit && snap.units.find((unit) => unit.name === state.mapUnit);
    const W = Math.max(360, Math.round(svg.clientWidth || 1200));
    const H = Math.max(260, Math.round(svg.clientHeight || 660));
    svg.setAttribute("viewBox", `0 0 ${W} ${H}`);
    const pad = 6;
    let cells = [];
    if (!drill) {
      const items = snap.units.filter((unit) => unit.total)
        .map((unit) => [unit.name, unit.bytes || unit.total])
        .sort((a, b) => b[1] - a[1]);
      cells = treemap(items, pad, pad, W - pad * 2, H - pad * 2);
    } else {
      const items = drill.functions.map((fn) => [fn.address, fn.size]).sort((a, b) => b[1] - a[1]);
      cells = treemap(items, pad, pad, W - pad * 2, H - pad * 2);
    }
    let html = "";
    let nth = 0;
    for (const cell of cells) {
      const x = cell.x + 1, y = cell.y + 1, w = Math.max(1, cell.w - 2), h = Math.max(1, cell.h - 2);
      let color, name, sub, kind, key;
      if (!drill) {
        const unit = snap.units.find((item) => item.name === cell.key);
        if (!unit) continue;
        const ratio = unit.total ? unit.exact / unit.total : 0;
        color = coverageColor(ratio);
        name = unit.name.replace(/\.(cpp|c|icp)$/, "");
        sub = `${unit.exact}/${unit.total} exact`;
        kind = "unit";
        key = unit.name;
      } else {
        const fn = drill.functions.find((item) => item.address === cell.key);
        if (!fn) continue;
        color = COLORS[fn.kind] || COLORS.missing;
        name = hex(fn.address);
        sub = fn.words != null ? `${fn.kind} · ${fn.words}w` : fn.kind;
        kind = "function";
        key = fn.address;
      }
      html += `<rect class="cell" x="${x}" y="${y}" width="${w}" height="${h}" rx="6"
        fill="${color}" fill-opacity="${drill ? 0.78 : 0.85}"
        style="animation-delay:${Math.min(400, nth++ * 4)}ms"
        data-kind="${kind}" data-key="${esc(String(key))}"
        data-name="${esc(name)}" data-sub="${esc(sub)}"></rect>`;
      if (w > 54 && h > 22) {
        const label = name.length > Math.floor(w / 7) ? name.slice(0, Math.max(3, Math.floor(w / 7))) + "…" : name;
        html += `<text class="cell-name" x="${x + 7}" y="${y + 16}" ${w < 90 ? 'style="font-size:9px"' : ""}>${esc(label)}</text>`;
        if (h > 36) html += `<text class="cell-sub" x="${x + 7}" y="${y + 29}">${esc(sub)}</text>`;
      }
    }
    if (drill && snap.worker?.address != null) {
      const fn = drill.functions.find((item) => item.address === snap.worker.address);
      if (fn) {
        const cell = cells.find((item) => item.key === fn.address);
        if (cell) html += `<rect class="pulse" x="${cell.x + 1}" y="${cell.y + 1}" width="${Math.max(1, cell.w - 2)}" height="${Math.max(1, cell.h - 2)}" rx="7"></rect>`;
      }
    }
    svg.innerHTML = html;
    svg.querySelectorAll("rect.cell").forEach((rect) => {
      rect.addEventListener("mousemove", (event) => showTip(event, `${rect.dataset.name}\n${rect.dataset.sub}`));
      rect.addEventListener("mouseleave", hideTip);
      rect.addEventListener("click", () => {
        if (rect.dataset.kind === "unit") {
          state.mapUnit = rect.dataset.key;
          renderView(false);
        } else {
          openFunction(Number(rect.dataset.key));
        }
      });
    });
  }

  function updatePulse() {
    const svg = $("mapSvg");
    if (!svg) return;
    const existing = svg.querySelector("rect.pulse");
    if (existing) existing.remove();
    const snap = state.snapshot;
    if (!snap || !state.mapUnit || snap.worker?.address == null) return;
    const unit = snap.units.find((item) => item.name === state.mapUnit);
    if (!unit) return;
    const fn = unit.functions.find((item) => item.address === snap.worker.address);
    if (!fn) return;
    const cell = [...svg.querySelectorAll("rect.cell")].find((rect) => rect.dataset.kind === "function" && Number(rect.dataset.key) === fn.address);
    if (!cell) return;
    const pulse = document.createElementNS("http://www.w3.org/2000/svg", "rect");
    pulse.setAttribute("class", "pulse");
    for (const attr of ["x", "y", "width", "height"]) pulse.setAttribute(attr, cell.getAttribute(attr));
    pulse.setAttribute("rx", "7");
    svg.appendChild(pulse);
  }

  function workerHtml(snap) {
    const worker = snap.worker || {};
    const running = worker.state === "running";
    return `<div class="worker-grid">
      <div>
        <div class="now-card glass">
          <div class="status-pill ${running ? "running" : ""}" style="margin:0 0 8px" data-live="state-pill"><i></i><span>${running ? "worker live" : worker.state || "idle"}</span></div>
          <div class="sym" data-live="symbol">${esc(worker.symbol || "Nothing running")}</div>
          <div class="addr" data-live="address">${worker.address ? hex(worker.address) : "—"}</div>
          <div class="now-grid">
            <div><span>PHASE</span><b data-live="phase">${esc(worker.phase || "—")}</b></div>
            <div><span>PASS</span><b data-live="pass">${worker.pass ?? "—"}</b></div>
            <div><span>ATTEMPT</span><b data-live="attempt">${worker.attempt ?? "—"}</b></div>
            <div><span>QUEUE</span><b data-live="queue">${worker.queue ?? "—"}${worker.queueTotal ? " / " + worker.queueTotal : ""}</b></div>
          </div>
        </div>
        <div class="controls glass" style="margin-top:12px">
          <div class="panel-head" style="margin-bottom:10px"><h2>RUN CONTROL</h2><span class="sub">${running ? "stop finishes the current attempt" : "ollama must be running"}</span></div>
          <div class="row"><label>PASSES</label><input type="number" id="optPasses" min="1" max="20" value="3"/></div>
          <div class="row"><label>ATTEMPTS</label><input type="number" id="optAttempts" min="1" max="20" value="2"/></div>
          <div class="row"><label>HANDOFF %</label><input type="number" id="optTarget" min="1" max="100" value="90"/></div>
          <div class="row"><label>RETRY</label><select id="optScope"><option>built</option><option>near</option><option>all</option></select></div>
          <div class="row" style="margin-top:14px">
            <button class="btn primary" id="startWorker" ${running ? "disabled" : ""}>Start worker</button>
            <button class="btn danger" id="stopWorker" ${running ? "" : "disabled"}>Stop</button>
          </div>
        </div>
      </div>
      <div class="panel glass">
        <div class="panel-head"><h2>ACTIVITY</h2><span class="sub" id="logAge">${worker.updated ? new Date(worker.updated * 1000).toLocaleTimeString() : ""}</span></div>
        <div class="log" id="workerLog" data-live="log">${esc(worker.log || "no worker output yet")}</div>
      </div>
    </div>`;
  }

  /* --------------------------------------------------------------- drawer */
  function openDrawer(unitName) {
    state.drawer = unitName;
    renderDrawer(unitName, true);
    $("drawer").classList.add("open");
  }

  function closeDrawer() {
    state.drawer = null;
    $("drawer").classList.remove("open");
  }

  function renderDrawer(unitName, animate) {
    const snap = state.snapshot;
    const unit = snap?.units.find((item) => item.name === unitName);
    if (!unit) return;
    $("drawerTitle").textContent = unit.name;
    $("drawerBody").innerHTML = unit.functions.map((fn) => `
      <div class="fn-row" data-fn="${fn.address}">
        <span class="addr">${hex(fn.address)}</span>
        <span class="pill ${fn.kind}">${fn.kind}</span>
        <span class="fn-name">${esc(fn.name || "?")}</span>
        <span class="words">${fn.size}B${fn.words != null ? " · " + fn.words + "w" : ""}</span>
      </div>`).join("");
    $("drawerBody").querySelectorAll("[data-fn]").forEach((row) => {
      row.addEventListener("click", () => openFunction(Number(row.dataset.fn)));
    });
  }

  async function openFunction(address) {
    const snap = state.snapshot;
    if (!snap) return;
    let source = null;
    for (const unit of snap.units) {
      const fn = unit.functions.find((item) => item.address === address);
      if (fn) { source = fn.source; break; }
    }
    if (!source) return toast("No recovered source for this function yet.");
    if (!hasTauri) return toast("Preview mode — source available in the desktop app.");
    try { await invoke("open_source", { path: source }); }
    catch (error) { toast(String(error)); }
  }

  /* ---------------------------------------------------------------- chrome */
  function bindChrome() {
    document.querySelectorAll(".nav").forEach((button) => {
      button.addEventListener("click", () => {
        closeDrawer();
        state.view = button.dataset.view;
        document.querySelectorAll(".nav").forEach((item) => item.classList.toggle("active", item === button));
        $("crumb").textContent = button.textContent.trim();
        state.mapUnit = null;
        renderView(true);
      });
    });
    $("winMin").addEventListener("click", () => hasTauri && invoke("window_action", { action: "minimize" }));
    $("winMax").addEventListener("click", () => hasTauri && invoke("window_action", { action: "maximize" }));
    $("winClose").addEventListener("click", () => hasTauri && invoke("window_action", { action: "close" }));
    $("drawerClose").addEventListener("click", closeDrawer);
    document.addEventListener("keydown", (event) => {
      if (event.key === "Escape") closeDrawer();
    });
  }

  function bindView() {
    if (state.view === "files") {
      const search = $("fileSearch");
      if (search) {
        search.addEventListener("input", () => { state.search = search.value; renderFileBody(); });
      }
      $("fileUnfinished")?.addEventListener("click", (event) => {
        state.unfinished = !state.unfinished;
        event.currentTarget.classList.toggle("on", state.unfinished);
        renderFileBody();
      });
      $("fileSort")?.addEventListener("change", (event) => { state.sort = event.target.value; renderFileBody(); });
      $("fileBody").addEventListener("click", (event) => {
        const row = event.target.closest("tr[data-unit]");
        if (row) openDrawer(row.dataset.unit);
      });
      renderFileBody();
    }
    if (state.view === "overview") {
      document.querySelectorAll("#view .file-mini[data-unit], #view .big-fn[data-unit]").forEach((row) => {
        row.addEventListener("click", () => openDrawer(row.dataset.unit));
      });
    }
    if (state.view === "map") {
      $("mapBack")?.addEventListener("click", () => { state.mapUnit = null; renderView(false); });
    }
    if (state.view === "worker") {
      $("startWorker")?.addEventListener("click", startWorker);
      $("stopWorker")?.addEventListener("click", stopWorker);
      const log = $("workerLog");
      if (log) log.scrollTop = log.scrollHeight;
    }
  }

  async function startWorker() {
    if (!hasTauri) return toast("Preview mode — start the desktop app.");
    const passes = Number($("optPasses").value) || 3;
    const attempts = Number($("optAttempts").value) || 2;
    const target = Number($("optTarget").value) || 90;
    const scope = $("optScope").value;
    try {
      await invoke("start_worker", { passes, attempts, target, typeRepair: true, retryScope: scope });
      toast("Worker starting…");
      setTimeout(() => refresh(true), 2500);
    } catch (error) { toast(String(error)); }
  }

  async function stopWorker() {
    if (!hasTauri) return toast("Preview mode — nothing to stop.");
    try { await invoke("stop_worker"); toast("Stop requested after the current attempt."); }
    catch (error) { toast(String(error)); }
  }

  /* ---------------------------------------------------------------- extras */
  function animateOverview() {
    document.querySelectorAll("[data-count]").forEach((el) => {
      const target = Number(el.dataset.count) || 0;
      const start = performance.now();
      const step = (now) => {
        const progress = clamp((now - start) / 800, 0, 1);
        const eased = 1 - Math.pow(1 - progress, 3);
        el.textContent = fmt(Math.round(target * eased));
        if (progress < 1) requestAnimationFrame(step);
      };
      requestAnimationFrame(step);
    });
    document.querySelectorAll("[data-meter]").forEach((el) => {
      requestAnimationFrame(() => { el.style.width = el.dataset.meter + "%"; });
    });
    const fg = document.querySelector(".ring-fg");
    if (fg) {
      const circumference = Number(fg.getAttribute("stroke-dasharray"));
      const target = Number(fg.getAttribute("stroke-dashoffset"));
      fg.setAttribute("stroke-dashoffset", String(circumference));
      requestAnimationFrame(() => requestAnimationFrame(() => fg.setAttribute("stroke-dashoffset", String(target))));
    }
  }

  let tipTimer = null;
  function showTip(event, text) {
    clearTimeout(tipTimer);
    tipTimer = setTimeout(() => {
      const tip = $("tip");
      tip.textContent = text;
      tip.classList.add("on");
      tip.style.left = Math.min(window.innerWidth - tip.offsetWidth - 14, event.clientX + 14) + "px";
      tip.style.top = Math.min(window.innerHeight - tip.offsetHeight - 14, event.clientY + 14) + "px";
    }, 60);
  }

  function hideTip() { clearTimeout(tipTimer); $("tip").classList.remove("on"); }

  function toast(message) {
    const el = $("toast");
    el.textContent = message;
    el.classList.add("on");
    clearTimeout(toast.timer);
    toast.timer = setTimeout(() => el.classList.remove("on"), 2600);
  }

  boot();
})();
