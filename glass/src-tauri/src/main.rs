#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use serde::Serialize;
use serde_json::Value;
use std::collections::hash_map::DefaultHasher;
use std::collections::{BTreeMap, HashMap, HashSet};
use std::hash::{Hash, Hasher};
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::time::{SystemTime, UNIX_EPOCH};
use tauri::State;

#[cfg(windows)]
use std::os::windows::process::CommandExt;

const HIDDEN: u32 = 0x08000000;

struct AppState {
    root: PathBuf,
}

fn project_root() -> PathBuf {
    if let Ok(executable) = std::env::current_exe() {
        let mut current = executable.parent();
        while let Some(path) = current {
            if path.join("decomp/config/retail-functions.json").is_file() {
                return path.to_path_buf();
            }
            current = path.parent();
        }
    }
    let manifest = PathBuf::from(env!("CARGO_MANIFEST_DIR"));
    manifest
        .parent()
        .and_then(Path::parent)
        .and_then(Path::parent)
        .map(Path::to_path_buf)
        .unwrap_or_else(|| PathBuf::from("."))
}

fn read_json(path: &Path) -> Option<Value> {
    std::fs::read_to_string(path)
        .ok()
        .and_then(|text| serde_json::from_str(&text).ok())
}

fn address(value: &Value) -> Option<u64> {
    match value {
        Value::String(text) => u64::from_str_radix(
            text.trim_start_matches("0x").trim_start_matches("0X"),
            16,
        )
        .ok(),
        Value::Number(number) => number.as_u64(),
        _ => None,
    }
}

fn size_of(value: &Value) -> u64 {
    value.as_u64().unwrap_or(0)
}

fn normalize_source(raw: &str, root: &Path) -> String {
    if raw.is_empty() {
        return String::new();
    }
    let path = Path::new(raw);
    if path.is_absolute() && path.exists() {
        return raw.to_string();
    }
    let text = raw.replace('\\', "/");
    if let Some(index) = text.find("/decomp/") {
        return root
            .join("decomp")
            .join(&text[index + 8..])
            .to_string_lossy()
            .into_owned();
    }
    if let Some(index) = text.find("decomp/") {
        return root.join(&text[index..]).to_string_lossy().into_owned();
    }
    root.join("decomp/config")
        .join(raw)
        .to_string_lossy()
        .into_owned()
}

fn tail(path: &Path, max_chars: usize) -> String {
    let text = std::fs::read_to_string(path).unwrap_or_default();
    let count = text.chars().count();
    if count <= max_chars {
        return text;
    }
    text.chars().skip(count - max_chars).collect()
}

fn now() -> f64 {
    SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .map(|duration| duration.as_secs_f64())
        .unwrap_or(0.0)
}

#[cfg(windows)]
fn pid_alive(pid: u32) -> bool {
    use std::ffi::c_void;
    extern "system" {
        fn OpenProcess(access: u32, inherit: i32, pid: u32) -> *mut c_void;
        fn GetExitCodeProcess(handle: *mut c_void, code: *mut u32) -> i32;
        fn QueryFullProcessImageNameW(handle: *mut c_void, flags: u32, name: *mut u16, size: *mut u32) -> i32;
        fn CloseHandle(handle: *mut c_void) -> i32;
    }
    const PROCESS_QUERY_LIMITED_INFORMATION: u32 = 0x1000;
    const STILL_ACTIVE: u32 = 259;
    unsafe {
        let handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, 0, pid);
        if handle.is_null() {
            return false;
        }
        let mut code = 0u32;
        let mut buffer = [0u16; 32768];
        let mut length = buffer.len() as u32;
        let running = GetExitCodeProcess(handle, &mut code) != 0 && code == STILL_ACTIVE;
        let named = QueryFullProcessImageNameW(handle, 0, buffer.as_mut_ptr(), &mut length) != 0;
        CloseHandle(handle);
        if !running || !named {
            return false;
        }
        let name = String::from_utf16_lossy(&buffer[..length as usize]).to_lowercase();
        name.ends_with("python.exe") || name.ends_with("pythonw.exe")
    }
}

#[cfg(not(windows))]
fn pid_alive(_pid: u32) -> bool {
    true
}

fn compute_stamp(root: &Path) -> String {
    let mut hasher = DefaultHasher::new();
    for relative in [
        "decomp/build/retail-functions.json",
        "decomp/config/retail-functions.json",
        "decomp/config/asm-functions.json",
        "decomp/build/build-coverage.json",
        "decomp/build/local-decomp-sweep/current.json",
        "decomp/build/local-decomp-sweep/worker.pid",
        "decomp/build/local-decomp-sweep/STOP",
    ] {
        relative.hash(&mut hasher);
        let path = root.join(relative);
        if let Ok(metadata) = std::fs::metadata(&path) {
            metadata.len().hash(&mut hasher);
            if let Ok(modified) = metadata.modified() {
                if let Ok(duration) = modified.duration_since(UNIX_EPOCH) {
                    duration.as_secs().hash(&mut hasher);
                    duration.subsec_nanos().hash(&mut hasher);
                }
            }
        }
    }
    format!("{:016x}", hasher.finish())
}

#[derive(Clone)]
struct RangeInfo {
    size: u64,
    name: String,
    unit: String,
}

#[derive(Clone)]
struct VerifiedInfo {
    source: String,
}

#[derive(Clone)]
struct CoveredInfo {
    kind: String,
    words: Option<u64>,
    source: String,
}

#[derive(Serialize)]
#[serde(rename_all = "camelCase")]
struct FunctionRow {
    address: u64,
    size: u64,
    name: String,
    kind: String,
    words: Option<u64>,
    source: String,
}

#[derive(Default)]
struct UnitAcc {
    total: u32,
    exact: u32,
    build: u32,
    asm: u32,
    missing: u32,
    bytes: u64,
    exact_bytes: u64,
    functions: Vec<FunctionRow>,
}

#[derive(Serialize)]
#[serde(rename_all = "camelCase")]
struct UnitRow {
    name: String,
    total: u32,
    exact: u32,
    build: u32,
    asm: u32,
    missing: u32,
    bytes: u64,
    bytes_left: u64,
    functions: Vec<FunctionRow>,
}

#[derive(Serialize)]
#[serde(rename_all = "camelCase")]
struct Totals {
    functions: usize,
    bytes: u64,
    verified: usize,
    verified_bytes: u64,
    builds: usize,
    missing: usize,
    combined: usize,
    combined_bytes: u64,
    units: usize,
    units_exact: usize,
}

#[derive(Serialize)]
#[serde(rename_all = "camelCase")]
struct WorkerInfo {
    pid: Option<u32>,
    state: String,
    address: Option<u64>,
    symbol: Option<String>,
    phase: Option<String>,
    pass: Option<u64>,
    attempt: Option<u64>,
    queue: Option<u64>,
    queue_total: Option<u64>,
    updated: Option<f64>,
    log: String,
    model: String,
}

#[derive(Serialize)]
#[serde(rename_all = "camelCase")]
struct Snapshot {
    stamp: String,
    totals: Totals,
    units: Vec<UnitRow>,
    worker: WorkerInfo,
    updated: f64,
}

fn build_snapshot(state: &AppState) -> Snapshot {
    let root = &state.root;
    let mut ranges: BTreeMap<u64, RangeInfo> = BTreeMap::new();
    if let Some(functions) = read_json(&root.join("decomp/build/retail-functions.json"))
        .as_ref()
        .and_then(|value| value.get("functions"))
        .and_then(Value::as_array)
    {
        for function in functions {
            let Some(address) = address(&function["address"]) else {
                continue;
            };
            let name = function["names"]
                .as_array()
                .and_then(|names| names.first())
                .and_then(Value::as_str)
                .unwrap_or("")
                .to_string();
            let unit = function
                .get("compilation_units")
                .and_then(Value::as_array)
                .and_then(|units| units.first())
                .and_then(|unit| unit.get("source"))
                .and_then(Value::as_str)
                .unwrap_or("(unknown)")
                .to_string();
            ranges.insert(
                address,
                RangeInfo {
                    size: size_of(&function["size"]),
                    name,
                    unit,
                },
            );
        }
    }

    let mut verified: HashMap<u64, VerifiedInfo> = HashMap::new();
    if let Some(functions) = read_json(&root.join("decomp/config/retail-functions.json"))
        .as_ref()
        .and_then(|value| value.get("functions"))
        .and_then(Value::as_array)
    {
        for function in functions {
            let Some(address) = address(&function["address"]) else {
                continue;
            };
            let source = function
                .get("variants")
                .and_then(Value::as_array)
                .and_then(|variants| variants.first())
                .and_then(|variant| variant.get("source"))
                .and_then(Value::as_str)
                .unwrap_or("");
            verified.insert(
                address,
                VerifiedInfo {
                    source: normalize_source(source, root),
                },
            );
        }
    }

    let mut asm: HashMap<u64, u64> = HashMap::new();
    if let Some(functions) = read_json(&root.join("decomp/config/asm-functions.json"))
        .as_ref()
        .and_then(|value| value.get("functions"))
        .and_then(Value::as_array)
    {
        for function in functions {
            if let Some(address) = address(&function["address"]) {
                asm.insert(address, size_of(&function["size"]));
            }
        }
    }

    let mut covered: HashMap<u64, CoveredInfo> = HashMap::new();
    if let Some(functions) = read_json(&root.join("decomp/build/build-coverage.json"))
        .as_ref()
        .and_then(|value| value.get("functions"))
        .and_then(Value::as_object)
    {
        for (key, value) in functions {
            let Some(address) =
                u64::from_str_radix(key.trim_start_matches("0x"), 16).ok()
            else {
                continue;
            };
            let kind = value.get("kind").and_then(Value::as_str).unwrap_or("");
            if kind == "missing" {
                continue;
            }
            covered.insert(
                address,
                CoveredInfo {
                    kind: kind.to_string(),
                    words: value.get("words").and_then(Value::as_u64),
                    source: normalize_source(
                        value.get("source").and_then(Value::as_str).unwrap_or(""),
                        root,
                    ),
                },
            );
        }
    }

    let mut units: BTreeMap<String, UnitAcc> = BTreeMap::new();
    for (address, info) in &ranges {
        let unit = units.entry(info.unit.clone()).or_default();
        unit.total += 1;
        unit.bytes += info.size;
        let mut row = FunctionRow {
            address: *address,
            size: info.size,
            name: info.name.clone(),
            kind: "missing".to_string(),
            words: None,
            source: String::new(),
        };
        if let Some(item) = verified.get(address) {
            row.kind = "exact".to_string();
            row.source = item.source.clone();
            unit.exact += 1;
            unit.exact_bytes += info.size;
        } else if let Some(item) = covered.get(address) {
            row.kind = "build".to_string();
            row.words = item.words;
            row.source = item.source.clone();
            let _ = &item.kind;
            unit.build += 1;
        } else if asm.contains_key(address) {
            row.kind = "asm".to_string();
            unit.asm += 1;
        } else {
            unit.missing += 1;
        }
        unit.functions.push(row);
    }

    let total_bytes: u64 = ranges.values().map(|info| info.size).sum();
    let verified_in_ranges: Vec<u64> = verified
        .keys()
        .copied()
        .filter(|address| ranges.contains_key(address))
        .collect();
    let verified_bytes: u64 = verified_in_ranges
        .iter()
        .filter_map(|address| ranges.get(address))
        .map(|info| info.size)
        .sum();
    let builds = covered
        .keys()
        .filter(|address| ranges.contains_key(address) && !verified.contains_key(address))
        .count();
    let missing = ranges
        .keys()
        .filter(|address| {
            !verified.contains_key(address) && !covered.contains_key(address) && !asm.contains_key(address)
        })
        .count();

    let mut union: HashSet<u64> = verified.keys().copied().collect();
    union.extend(asm.keys().copied());
    let combined = union.len();
    let combined_bytes: u64 = union
        .iter()
        .map(|address| {
            ranges
                .get(address)
                .map(|info| info.size)
                .or_else(|| asm.get(address).copied())
                .unwrap_or(0)
        })
        .sum();

    let unit_rows: Vec<UnitRow> = units
        .into_iter()
        .map(|(name, unit)| UnitRow {
            name,
            total: unit.total,
            exact: unit.exact,
            build: unit.build,
            asm: unit.asm,
            missing: unit.missing,
            bytes: unit.bytes,
            bytes_left: unit.bytes - unit.exact_bytes,
            functions: unit.functions,
        })
        .collect();
    let units_exact = unit_rows
        .iter()
        .filter(|unit| unit.exact == unit.total)
        .count();

    let run = root.join("decomp/build/local-decomp-sweep");
    let current = read_json(&run.join("current.json"));
    let pid = std::fs::read_to_string(run.join("worker.pid"))
        .ok()
        .and_then(|text| text.trim().parse::<u32>().ok());
    let stopping = run.join("STOP").exists();
    let updated = current
        .as_ref()
        .and_then(|value| value.get("updated"))
        .and_then(Value::as_f64)
        .unwrap_or(0.0);
    let alive = pid.map(pid_alive).unwrap_or(false);
    let worker_state = if stopping && alive {
        "stopping"
    } else if alive && now() - updated < 900.0 {
        "running"
    } else if alive {
        "idle"
    } else {
        "stopped"
    };
    let worker = WorkerInfo {
        pid,
        state: worker_state.to_string(),
        address: current
            .as_ref()
            .and_then(|value| value.get("address"))
            .and_then(|value| address(value)),
        symbol: current
            .as_ref()
            .and_then(|value| value.get("symbol"))
            .and_then(Value::as_str)
            .map(str::to_string),
        phase: current
            .as_ref()
            .and_then(|value| value.get("phase"))
            .and_then(Value::as_str)
            .map(str::to_string),
        pass: current
            .as_ref()
            .and_then(|value| value.get("pass"))
            .and_then(Value::as_u64)
            .or_else(|| {
                current
                    .as_ref()
                    .and_then(|value| value.get("queue"))
                    .and_then(|value| value.get("pass_number"))
                    .and_then(Value::as_u64)
            }),
        attempt: current
            .as_ref()
            .and_then(|value| value.get("attempt"))
            .and_then(Value::as_u64),
        queue: current
            .as_ref()
            .and_then(|value| value.get("queue"))
            .and_then(|value| value.get("position"))
            .and_then(Value::as_u64),
        queue_total: current
            .as_ref()
            .and_then(|value| value.get("queue"))
            .and_then(|value| value.get("total"))
            .and_then(Value::as_u64),
        updated: if updated > 0.0 { Some(updated) } else { None },
        log: tail(&run.join("worker.out.log"), 6000),
        model: std::env::var("SOR_MODEL").unwrap_or_else(|_| "qwen3-coder:30b".to_string()),
    };

    Snapshot {
        stamp: compute_stamp(root),
        totals: Totals {
            functions: ranges.len(),
            bytes: total_bytes,
            verified: verified_in_ranges.len(),
            verified_bytes,
            builds,
            missing,
            combined,
            combined_bytes,
            units: unit_rows.len(),
            units_exact,
        },
        units: unit_rows,
        worker,
        updated: now(),
    }
}

#[tauri::command]
fn stamp(state: State<AppState>) -> String {
    compute_stamp(&state.root)
}

#[tauri::command]
fn snapshot(state: State<AppState>) -> Result<Snapshot, String> {
    Ok(build_snapshot(&state))
}

#[tauri::command]
fn start_worker(
    state: State<AppState>,
    passes: u32,
    attempts: u32,
    target: f64,
    type_repair: bool,
    retry_scope: String,
) -> Result<String, String> {
    let root = &state.root;
    let script = root.join("decomp/tools/worker_control.py");
    if !script.is_file() {
        return Err(format!("worker control missing: {}", script.display()));
    }
    let mut args = vec![
        "-B".to_string(),
        script.to_string_lossy().into_owned(),
        "start".to_string(),
        "--passes".to_string(),
        passes.to_string(),
        "--attempts".to_string(),
        attempts.to_string(),
        "--target".to_string(),
        target.to_string(),
        "--retry-scope".to_string(),
        retry_scope,
    ];
    if type_repair {
        args.push("--type-repair".to_string());
    }
    let mut command = Command::new("python");
    command
        .args(&args)
        .current_dir(root)
        .stdin(Stdio::null());
    #[cfg(windows)]
    command.creation_flags(HIDDEN);
    let output = command.output().map_err(|error| error.to_string())?;
    let stdout = String::from_utf8_lossy(&output.stdout).trim().to_string();
    let stderr = String::from_utf8_lossy(&output.stderr).trim().to_string();
    if !output.status.success() {
        let message = serde_json::from_str::<Value>(&stderr)
            .ok()
            .and_then(|value| value.get("error").and_then(Value::as_str).map(str::to_string))
            .unwrap_or_else(|| {
                if !stderr.is_empty() {
                    stderr
                } else if !stdout.is_empty() {
                    stdout
                } else {
                    "worker start failed".to_string()
                }
            });
        return Err(message);
    }
    Ok(if stdout.is_empty() {
        "worker started".to_string()
    } else {
        stdout
    })
}

#[tauri::command]
fn stop_worker(state: State<AppState>) -> Result<(), String> {
    let run = state.root.join("decomp/build/local-decomp-sweep");
    std::fs::create_dir_all(&run).map_err(|error| error.to_string())?;
    std::fs::write(run.join("STOP"), b"stop").map_err(|error| error.to_string())
}

#[tauri::command]
fn open_source(path: String) -> Result<(), String> {
    let target = PathBuf::from(&path);
    if !target.exists() {
        return Err(format!("source missing: {}", target.display()));
    }
    opener::open(&target).map_err(|error| error.to_string())
}

#[tauri::command]
fn open_path(path: String) -> Result<(), String> {
    let target = PathBuf::from(&path);
    if !target.exists() {
        return Err(format!("path missing: {}", target.display()));
    }
    opener::open(&target).map_err(|error| error.to_string())
}

#[tauri::command]
fn window_action(window: tauri::Window, action: String) -> Result<(), String> {
    let result = match action.as_str() {
        "minimize" => window.minimize(),
        "maximize" => {
            if window.is_maximized().unwrap_or(false) {
                window.unmaximize()
            } else {
                window.maximize()
            }
        }
        "close" => window.close(),
        _ => Ok(()),
    };
    result.map_err(|error| error.to_string())
}

fn main() {
    tauri::Builder::default()
        .manage(AppState {
            root: project_root(),
        })
        .invoke_handler(tauri::generate_handler![
            stamp,
            snapshot,
            start_worker,
            stop_worker,
            open_source,
            open_path,
            window_action
        ])
        .run(tauri::generate_context!())
        .expect("failed to run SOR Decomp");
}
