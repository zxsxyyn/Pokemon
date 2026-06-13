# 简化版递归统计脚本
param(
    [string]$Path = ".",
    [switch]$Detail
)

Write-Host "正在统计目录: $Path" -ForegroundColor Cyan
Write-Host ""

$totalLines = 0
$fileCount = 0

# 获取所有文件
$files = Get-ChildItem -Path $Path -File -Recurse

foreach ($file in $files) {
    # 读取文件内容并统计行数
    $content = Get-Content $file.FullName -ErrorAction SilentlyContinue
    if ($content) {
        $lineCount = $content.Count
        $totalLines += $lineCount
        $fileCount++
        
        if ($Detail) {
            Write-Host "$($file.Name): $lineCount 行"
        }
    }
}

# 输出结果
Write-Host "`n========================================"
Write-Host "统计完成！"
Write-Host "========================================"
Write-Host "目录路径: $((Resolve-Path $Path).Path)"
Write-Host "文件数量: $fileCount"
Write-Host "总行数: $totalLines"
Write-Host "========================================"