param(
    [string]$Compiler = 'mwcps2-2.4-001213',
    [string]$FlagSets = '[]',
    [string]$TargetFile,
    [string]$SourceFile,
    [string]$Name = 'sod-matrix',
    [string]$CompilerList = ''
)
$ProgressPreference = 'SilentlyContinue'
$target = Get-Content $TargetFile -Raw
$source = Get-Content $SourceFile -Raw
$flagsList = $FlagSets | ConvertFrom-Json
$comps = @($Compiler)
if ($CompilerList -ne '') { $comps = $CompilerList | ConvertFrom-Json }
foreach ($comp in $comps) {
    foreach ($flags in $flagsList) {
        $body = @{ platform = 'ps2'; compiler = $comp; compiler_flags = $flags
                   source_code = $source; target_asm = $target; name = $Name } |
                ConvertTo-Json -Depth 10 -Compress
        $bytes = [System.Text.Encoding]::UTF8.GetBytes($body)
        try {
            $r = Invoke-WebRequest -Uri 'https://www.decomp.me/api/scratch' -Method Post `
                -Body $bytes -ContentType 'application/json; charset=utf-8' -TimeoutSec 120 -UseBasicParsing
            $s = $r.Content | ConvertFrom-Json
            $h = @{ Authorization = "Bearer $($s.claim_token)" }
            $b = [System.Text.Encoding]::UTF8.GetBytes('{}')
            $c = Invoke-WebRequest -Uri "https://www.decomp.me/api/scratch/$($s.slug)/compile" -Method Post `
                -Body $b -ContentType 'application/json; charset=utf-8' -Headers $h -TimeoutSec 180 -UseBasicParsing
            $res = $c.Content | ConvertFrom-Json
            $j = $res.diff_output
            $co = ($res.compiler_output -replace "`r?`n", ' ')
            if ($null -eq $co) { $co = '' }
            if ($co.Length -gt 160) { $co = $co.Substring(0, 160) }
            Write-Output ("{0}`t{1}`t{2}/{3}`tsuccess={4}`t{5}`t{6}" -f $comp, $flags, $j.current_score, $j.max_score, $res.success, $s.slug, $co)
        }
        catch {
            Write-Output ("{0}`t{1}`tERROR`t{2}" -f $comp, $flags, $_.Exception.Message)
        }
    }
}
