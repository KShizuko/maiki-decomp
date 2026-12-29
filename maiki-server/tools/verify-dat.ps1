param(
    [string]$Client = '',
    [string]$Out = '',
    [string]$Check = '',
    [switch]$All,
    [switch]$SelfTest,
    [switch]$BreakControl
)
$ErrorActionPreference = 'Stop'

Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
using System.IO;
using System.Text;

public class VerifyTable
{
    readonly string root;
    readonly Dictionary<uint, uint[]> index = new Dictionary<uint, uint[]>();
    public readonly SortedDictionary<uint, string> Motions = new SortedDictionary<uint, string>();
    public readonly List<string> Skipped = new List<string>();
    public int Loose, Packed;

    public static uint Hash(string path)
    {
        byte[] text = Encoding.ASCII.GetBytes(path.ToLowerInvariant().Replace('/', '\\'));
        byte[] buf = new byte[256];
        Array.Copy(text, buf, Math.Min(text.Length, 256));
        uint[] d = new uint[64];
        for (int k = 0; k < 64; k++) d[k] = BitConverter.ToUInt32(buf, 4 * k);
        int n = 0;
        while (n < 62 && d[n] != 0) n++;
        d[n] = 0x9BE74448; d[n + 1] = 0x66F42C48;
        unchecked
        {
            uint v = 0xF4FA8928, a = 0x37A8470E, b = 0x7758B42B;
            for (int k = 0; k <= n + 1; k++)
            {
                v = (v << 1) | (v >> 31);
                uint x = 0x267B0B11 ^ v;
                a ^= d[k]; b ^= d[k];
                ulong p = (ulong)a * (((x + b) | 0x02040801) & 0xBFEF7FDF);
                ulong q = (ulong)b * (((x + a) | 0x00804021) & 0x7DFEFBFF);
                uint hi = (uint)(p >> 32);
                ulong s = (ulong)(uint)p + hi + (hi != 0 ? 1u : 0u);
                a = (uint)s + (s > 0xFFFFFFFF ? 1u : 0u);
                ulong twice = (q >> 32) * 2;
                ulong t = (ulong)(uint)q + (uint)twice + (twice > 0xFFFFFFFF ? 1u : 0u);
                b = t > 0xFFFFFFFF ? (uint)t + 2 : (uint)t;
            }
            return a ^ b;
        }
    }

    public VerifyTable(string client)
    {
        root = client;
        foreach (string line in File.ReadAllLines(Path.Combine(client, "ini\\3dmotion.ini"), Encoding.GetEncoding(28591)))
        {
            int at = line.IndexOf('=');
            uint key;
            if (at < 1 || !uint.TryParse(line.Substring(0, at), out key)) continue;
            string path = line.Substring(at + 1).Trim();
            if (path != "") Motions[key] = path;
        }
        using (BinaryReader r = new BinaryReader(File.OpenRead(Path.Combine(client, "c3.Dnp"))))
        {
            byte[] head = r.ReadBytes(0x28);
            if (head.Length != 0x28 || Encoding.ASCII.GetString(head, 0, 18) != "DawnPack.TqDigital") throw new InvalidDataException("c3.Dnp is not the package expected");
            uint count = BitConverter.ToUInt32(head, 0x24);
            for (uint k = 0; k < count; k++) { uint h = r.ReadUInt32(); index[h] = new uint[] { r.ReadUInt32(), r.ReadUInt32() }; }
        }
    }

    byte[] Find(string path, out bool loose)
    {
        string file = Path.Combine(root, path.Replace('/', '\\'));
        loose = File.Exists(file);
        if (loose) return File.ReadAllBytes(file);
        uint[] e;
        if (!index.TryGetValue(Hash(path), out e)) return null;
        using (BinaryReader r = new BinaryReader(File.OpenRead(Path.Combine(root, "c3.Dnp")))) { r.BaseStream.Position = e[1]; return r.ReadBytes((int)e[0]); }
    }

    static string Read(byte[] d, int[] v)
    {
        if (d.Length < 16 || Encoding.ASCII.GetString(d, 0, 16) != "MAXFILE C3 00001") return "not a C3 file";
        long at = 16;
        while (at + 8 <= d.Length)
        {
            int o = (int)at;
            uint length = BitConverter.ToUInt32(d, o + 4);
            if (Encoding.ASCII.GetString(d, o, 4) == "MOTI")
            {
                if (o + 24 > d.Length) return "cut short";
                if (BitConverter.ToUInt32(d, o + 8) != 1) return "its first motion has more than one bone";
                string kind = Encoding.ASCII.GetString(d, o + 16, 4);
                if (kind != "ZKEY") return "its first motion is " + kind + ", not ZKEY";
                uint keys = BitConverter.ToUInt32(d, o + 20);
                if (keys == 0) return "no key frames";
                long k = o + 24 + 30L * (keys / 2);
                if (k + 30 > d.Length) return "cut short";
                for (int n = 0; n < 3; n++) v[n] = (int)Math.Truncate((double)BitConverter.ToSingle(d, (int)k + 18 + 4 * n));
                return null;
            }
            at += 8 + (long)length;
        }
        return "no motion in it";
    }

    public byte[] Build(uint[] keys)
    {
        MemoryStream m = new MemoryStream();
        BinaryWriter w = new BinaryWriter(m);
        foreach (uint key in keys)
        {
            string path;
            if (!Motions.TryGetValue(key, out path)) { Skipped.Add(key + ": no line in 3dmotion.ini"); continue; }
            bool loose;
            byte[] d = Find(path, out loose);
            if (d == null) { Skipped.Add(key + ": " + path + " is not there"); continue; }
            int[] v = new int[3];
            string why = Read(d, v);
            if (why != null) { Skipped.Add(key + ": " + path + ": " + why); continue; }
            if (loose) Loose++; else Packed++;
            w.Write(key); w.Write(v[0]); w.Write(v[1]); w.Write(v[2]); w.Write(1);
        }
        w.Flush();
        return m.ToArray();
    }
}
'@

[uint32[]]$known = @(1000110, 1000111, 1000120, 1000121, 1000130, 1000131, 1000140, 1000311, 1000321, 1000330, 1000331, 1000340, 1000341) + (1000350..1000352) + (1000390..1000399) +
    @(2000100, 2000101, 2000110, 2000111, 2000120, 2000121, 2000130, 2000131, 2000311, 2000321, 2000330, 2000331, 2000340, 2000341) + (2000350..2000352) + (2000390..2000399)

function Get-Keys([VerifyTable]$Table) {
    if (-not $All) { return , $known }
    return , [uint32[]]@($Table.Motions.Keys | Where-Object { ($_ -ge 1000110 -and $_ -le 1000399) -or ($_ -ge 2000100 -and $_ -le 2000399) })
}

if ($SelfTest) {
    $dir = Join-Path ([IO.Path]::GetTempPath()) ('verify-dat-' + [Guid]::NewGuid().ToString('N'))
    New-Item -ItemType Directory "$dir\ini", "$dir\c3\0001" | Out-Null
    $bad = 0
    function Assert-Same([string]$What, $Got, $Want) { if ("$Got" -ceq "$Want") { Write-Output "PASS $What" } else { Write-Output "FAIL ${What}: got '$Got', expected '$Want'"; $script:bad++ } }
    try {
        function New-Motion([single[][]]$Places) {
            $m = New-Object IO.MemoryStream; $w = New-Object IO.BinaryWriter $m
            $w.Write([Text.Encoding]::ASCII.GetBytes('MAXFILE C3 00001MOTI')); $w.Write([int](16 + 30 * $Places.Count)); $w.Write(1); $w.Write(2 * $Places.Count)
            $w.Write([Text.Encoding]::ASCII.GetBytes('ZKEY')); $w.Write([int]$Places.Count)
            for ($i = 0; $i -lt $Places.Count; $i++) { $w.Write([uint16](2 * $i)); foreach ($f in 0, 0, 0, 1) { $w.Write([single]$f) }; foreach ($f in $Places[$i]) { $w.Write([single]$f) } }
            $w.Flush(); return , $m.ToArray()
        }
        $files = [ordered]@{
            'c3/0001/a.c3' = New-Motion @(@(1.9, -2.9, 3), @(10.7, -6.5, -178.9), @(5, 5, 5))
            'c3/0001/b.c3' = New-Motion @(@(0, 0, 0), @(1, 1, 1), @(-0.5, 7.99, -170.2), @(9, 9, 9))
            'c3/0001/c.c3' = New-Motion @(, @(100, 100, 100))
        }
        $p = New-Object IO.MemoryStream; $w = New-Object IO.BinaryWriter $p
        $w.Write([Text.Encoding]::ASCII.GetBytes('DawnPack.TqDigital' + ("`0" * 14))); $w.Write(1000); $w.Write([int]$files.Count)
        $at = 0x28 + 12 * $files.Count
        foreach ($k in $files.Keys) { $w.Write([VerifyTable]::Hash($k)); $w.Write([int]$files[$k].Length); $w.Write([int]$at); $at += $files[$k].Length }
        foreach ($k in $files.Keys) { $w.Write([byte[]]$files[$k]) }
        $w.Flush(); [IO.File]::WriteAllBytes("$dir\c3.Dnp", $p.ToArray())
        [IO.File]::WriteAllText("$dir\ini\3dmotion.ini", "[x]`r`n1000110=c3/0001/a.c3`r`n1000120=c3/0001/b.c3`r`n1000130=c3/0001/c.c3`r`n1000140=c3/0001/none.c3`r`n")
        [IO.File]::WriteAllBytes("$dir\c3\0001\c.c3", (New-Motion @(, @(-3.2, 2.7, 4))))
        $t = New-Object VerifyTable $dir
        $b = $t.Build([uint32[]](1000110, 1000120, 1000130, 1000140, 1000150))
        $rec = for ($i = 0; $i -lt $b.Length; $i += 20) { (0..4 | ForEach-Object { [BitConverter]::ToInt32($b, $i + 4 * $_) }) -join ' ' }
        Assert-Same 'the hash of a path the client holds' ('{0:X8}' -f [VerifyTable]::Hash('c3\0001\000\110.c3')) $(if ($BreakControl) { '00000000' } else { '7F5DD58F' })
        Assert-Same 'the hash takes / and capitals as the client does' ([VerifyTable]::Hash('C3/0001/000/110.c3')) ([VerifyTable]::Hash('c3\0001\000\110.c3'))
        Assert-Same 'the middle of three keys, cut toward zero' $rec[0] '1000110 10 -6 -178 1'
        Assert-Same 'the third of four keys' $rec[1] '1000120 0 7 -170 1'
        Assert-Same 'the loose file goes before the package' $rec[2] '1000130 -3 2 4 1'
        Assert-Same 'where they came from' "$($t.Packed) $($t.Loose)" '2 1'
        Assert-Same 'a missing file and a missing line are named, not written' "$($rec.Count) $($t.Skipped.Count)" '3 2'
        Assert-Same 'the known models' $known.Count 53
    }
    finally { Remove-Item -LiteralPath $dir -Recurse -Force }
    Write-Output $(if ($bad) { "self-test: $bad failed" } else { 'self-test: all checks passed' })
    exit $(if ($bad) { 1 } else { 0 })
}

if (-not $Client) { throw 'give the client''s folder with -Client' }
$Client = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Client)
foreach ($f in 'ini\3dmotion.ini', 'c3.Dnp') { if (-not (Test-Path -LiteralPath (Join-Path $Client $f) -PathType Leaf)) { throw "not a client's folder: no $f in $Client" } }
$table = New-Object VerifyTable $Client

if ($Check) {
    $theirs = [IO.File]::ReadAllBytes($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Check))
    if (-not $theirs.Length -or $theirs.Length % 20) { Write-Output "FAIL $Check is no such table: $($theirs.Length) bytes"; exit 1 }
    [uint32[]]$keys = for ($i = 0; $i -lt $theirs.Length; $i += 20) { [BitConverter]::ToUInt32($theirs, $i) }
    $ours = $table.Build($keys)
    foreach ($s in $table.Skipped) { Write-Output "  not in the client: $s" }
    $same = [BitConverter]::ToString($ours) -eq [BitConverter]::ToString($theirs)
    Write-Output ('{0} {1} records, {2}' -f $(if ($same) { 'PASS' } else { 'FAIL' }), $keys.Count, $(if ($same) { 'all as the client has them' } else { 'not all as the client has them' }))
    exit $(if ($same) { 0 } else { 1 })
}

if (-not $Out) { $Out = Join-Path $PSScriptRoot '..\database\verify.dat' }
$bytes = $table.Build((Get-Keys $table))
foreach ($s in $table.Skipped) { Write-Output "  left out: $s" }
if (-not $bytes.Length) { throw 'no record made' }
for ($i = 0; $i -lt $bytes.Length; $i++) { if ($bytes[$i] -eq 0x1A -or ($bytes[$i] -eq 0x0D -and $i + 1 -lt $bytes.Length -and $bytes[$i + 1] -eq 0x0A)) { throw "byte $i of the table would be misread by the server; nothing written" } }
$to = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Out)
[IO.File]::WriteAllBytes($to, $bytes)
Write-Output ('{0}: {1} records ({2} from the package, {3} from loose files)' -f $to, ($bytes.Length / 20), $table.Packed, $table.Loose)
exit 0
