<?php
namespace ZM;
require_once('database.php');
require_once('Object.php');

class Model extends ZM_Object {
  protected static $table = 'Models';

	protected $defaults = array(
			'Id'                  => null,
			'Name'                => '',
      'ManufacturerId'      => null,
			);

} # end class Model
?>
