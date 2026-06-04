<?php
namespace ZM;
require_once('Object.php');

class MontageLayout extends ZM_Object {
  protected static $table = 'MontageLayouts';
  protected $defaults = array(
    'Id' => null,
    'Name' => '',
    'Positions' => 0,
  );

} // end class MontageLayout
?>
