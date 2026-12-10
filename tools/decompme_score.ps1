param(
    [string]$Compiler = 'mwcps2-2.4-001213',
    [string]$Flags = '-O3',
    [string]$TargetFile,
    [string]$SourceFile,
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
[pscustomobject]@{
    compiler = $Compiler
    flags = $Flags
    score = $diff.current_score
    max_score = $diff.max_score
    slug = $scratch.slug
    current = (($diff.rows | ForEach-Object {
        (($_.current.text | ForEach-Object { $_.text }) -join '')
    }) -join "`n")
} | ConvertTo-Json -Compress

