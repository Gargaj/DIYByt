<?php
$files = glob("*.fnt");
foreach($files as $f)
{
  $fnt = @file_get_contents(@$f);
  if (!$fnt)
  {
    exit();
  }

  $bitmapWidth = 0;
  $bitmapHeight = 0;

  list($name,) = explode(".", $f);
  $sanitizedName = preg_replace("/[^a-z0-9]/","_",$name);

  if (preg_match("/scaleW=(\d+)/",$fnt,$m)) $bitmapWidth = (int)$m[1];
  if (preg_match("/scaleH=(\d+)/",$fnt,$m)) $bitmapHeight = (int)$m[1];

  $tgaFile = $name . "_0.tga";
  $tga = file_get_contents($tgaFile);
  $tga = substr($tga, 18, $bitmapWidth * $bitmapHeight);

  $outFile = "../src/fonts/" . $name . ".h";

  $data = "#include \"font.h\"\r\n";
  $data .= "\r\n";

  $data .= "const unsigned char ".$sanitizedName."_bitmap[] = {\r\n";
  for($x=0; $x<strlen($tga); $x++)
  {
    if (($x&15) == 0) $data .= "  ";
    $data .= sprintf(" %3d,", ord($tga[$x]));
    if (($x&15) == 15) $data .= "\r\n";
  }
  $data .= "};\r\n";
  $data .= "\r\n";
  
  $data .= "const FONT_CHARACTER ".$sanitizedName."_characters[] = {\r\n";
  $n = 0;
  if (preg_match_all("/^char id=(\d+)\s+x=(\d+)\s+y=(\d+)\s+width=(\d+)\s+height=(\d+)\s+xoffset=(\d+)\s+yoffset=(\d+)\s+xadvance=(\d+)\s+/m",$fnt,$m, PREG_SET_ORDER))
  {
    $data .= sprintf("  /*  C    X    Y    W    H   XO   YO   XA */\r\n");
    foreach($m as $v)
    {
      $data .= sprintf("  { %3d, %3d, %3d, %3d, %3d, %3d, %3d, %3d, },\r\n", $v[1], $v[2], $v[3], $v[4], $v[5], $v[6], $v[7], $v[8]);
      $n++;
    }
  }
  $data .= "};\r\n";
  $data .= "\r\n";

  $data .= "FONT ".$sanitizedName." = {\r\n";
  $data .= "  ".$sanitizedName."_bitmap,\r\n";
  $data .= sprintf("  %d,\r\n",$bitmapWidth);
  $data .= sprintf("  %d,\r\n",$bitmapHeight);
  $data .= "  ".$sanitizedName."_characters,\r\n";
  $data .= sprintf("  %d\r\n",$n);
  $data .= "};\r\n";

  file_put_contents($outFile, $data);
}
?>