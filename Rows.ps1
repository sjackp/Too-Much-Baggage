param([string]$Destination)
$count=20 # Default and 19 styles
Add-Type -AssemblyName System.Drawing
$null=New-Item -ItemType Directory -Path $Destination -Force
$font=[Drawing.Font]::new('Segoe UI',54,[Drawing.FontStyle]::Regular,[Drawing.GraphicsUnit]::Pixel)
$ink=[Drawing.SolidBrush]::new([Drawing.Color]::FromArgb(37,37,51))
$format=[Drawing.StringFormat]::GenericTypographic.Clone()
$format.LineAlignment=[Drawing.StringAlignment]::Center
for($i=-1;$i -lt 2*$count;$i++){
    $bmp=[Drawing.Bitmap]::new(976,128)
    $g=[Drawing.Graphics]::FromImage($bmp)
    $g.TextRenderingHint=[Drawing.Text.TextRenderingHint]::AntiAliasGridFit
    $brush=[Drawing.Brushes]::White
    if($i -ge 0) {
        $brush=$ink
        $g.CompositingMode=[Drawing.Drawing2D.CompositingMode]::SourceCopy
        $g.Clear([Drawing.Color]::FromArgb(253,255,255,255))
        for($x=776;$x -lt 976;$x++) {
            $alpha=[int](253 - 140*($x-776)/199)
            $stripe=[Drawing.Pen]::new([Drawing.Color]::FromArgb($alpha,255,255,255))
            $g.DrawLine($stripe,$x,0,$x,127)
            $stripe.Dispose()
        }
    }
    $g.CompositingMode=[Drawing.Drawing2D.CompositingMode]::SourceOver
    $format.Alignment=[Drawing.StringAlignment]::Near
    $g.DrawString('Stash Bags',$font,$brush,[Drawing.RectangleF]::new(32, -2, 650,128),$format)
    if($i -ge 0) {
        $value=if($i%$count){'{0:00} / {1:00}' -f ($i%$count),($count-1)} else {'Default'}
        if($i -ge $count){$value="<  $value  >"}
        $format.Alignment=[Drawing.StringAlignment]::Far
        $g.DrawString($value,$font,$brush,[Drawing.RectangleF]::new(478,-2,466,128),$format)
    }
    $bmp.Save((Join-Path $Destination "row$i.png"),[Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose()
    $bmp.Dispose()
}
$format.Dispose()
$font.Dispose()
$ink.Dispose()
