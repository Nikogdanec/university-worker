$ErrorActionPreference = 'Stop'
$OutputEncoding = [Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
$year = (Get-Date).Year
function Test-Selection($lines, $expected) {
    $out = $lines | & "$PSScriptRoot\university.exe"
    if ($LASTEXITCODE -ne 0 -or $out[-1] -cne $expected -or $out[-2] -notlike 'Стаж более*') {
        throw ($out -join "`n")
    }
    "OK — $expected"
}
Test-Selection @(3,'Орлова А.','Старший преподаватель',110000,($year-7),'Саркисян А.','Методист',90000,($year-5),'Беридзе Г.','Доцент',130000,$year,5) 'Орлова'
Test-Selection @(0,0) 'Таких сотрудников нет.'
Test-Selection @(1,'Ли А.','Доцент',130000,($year-5),5) 'Таких сотрудников нет.'
Test-Selection @('abc',1,'  ','Беридзе Г.','Доцент',-1,'130000.50',($year+1),($year-1),-1,0) 'Беридзе'
