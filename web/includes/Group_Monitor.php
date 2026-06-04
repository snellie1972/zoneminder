<?php
namespace ZM;

class Group_Monitor extends ZM_Object {
  protected static $table = 'Groups_Monitors';
  protected $defaults = array(
      'Id'        =>  null,
      'GroupId'   =>  null,
      'MonitorId' =>  null,
      );

} # end class Group_Monitor
?>
