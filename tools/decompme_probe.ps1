param(
    [string]$ProgressPreference = 'SilentlyContinue',
    [string]$Compiler = 'mwcps2-2.4-001213',
    [string]$Flags = '-O3',
    [string]$TargetFile = 'decomp/experiments/cases/rad_set.s',
    [string]$SourceFile = 'decomp/experiments/cases/rad_set.cpp',
    [string]$Name = 'sod-probe'
)
$ProgressPreference = 'SilentlyContinue'
$target = Get-Content $TargetFile -Raw
$source = Get-Content $SourceFile -Raw
$body = @{ platform = 'ps2'; compiler = $Compiler; compiler_flags = $Flags
           source_code = $source; target_asm = $target; name = $Name } |
        ConvertTo-Json -Depth 10 -Compress
$bytes = [System.Text.Encoding]::UTF8.GetBytes($body)
$response = Invoke-WebRequest -Uri 'https://www.decomp.me/api/scratch' -Method Post `
    -Body $bytes -ContentType 'application/json; charset=utf-8' -TimeoutSec 120 -UseBasicParsing
$scratch = $response.Content | ConvertFrom-Json
$headers = @{ Authorization = "Bearer $($scratch.claim_token)" }
$compile_body = [System.Text.Encoding]::UTF8.GetBytes('{}')
$compile_response = Invoke-WebRequest -Uri "https://www.decomp.me/api/scratch/$($scratch.slug)/compile" `
    -Method Post -Body $compile_body -ContentType 'application/json; charset=utf-8' `
    -Headers $headers -TimeoutSec 180 -UseBasicParsing
$result = $compile_response.Content | ConvertFrom-Json
$diff = $result.diff_output
"$Compiler $Flags  score $($diff.current_score) / $($diff.max_score)  https://www.decomp.me/scratch/$($scratch.slug)"
foreach ($row in $diff.rows) {
    $base = (($row.base.text | ForEach-Object { $_.text }) -join '').Trim()
    $cur = ''
    if ($row.current.text -is [array]) {
        $cur = (($row.current.text | ForEach-Object { $_.text }) -join '').Trim()
    }
    if ($base -ne $cur) { "   {0,-30} | {1}" -f $base, $cur }
}

