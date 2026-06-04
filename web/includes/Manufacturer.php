<?php
namespace ZM;
require_once('database.php');
require_once('Object.php');


class Manufacturer extends ZM_Object {
  protected static $table = 'Manufacturers';

	protected $defaults = array(
			'Id'                  => null,
			'Name'                => '',
			);

} # end class Manufacturer
?>
