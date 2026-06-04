<?php
namespace ZM;

require_once('database.php');
require_once('Object.php');

class Control extends ZM_Object {
  protected static $table = 'Controls';

  protected $defaults = array(
    'Id'  =>  null,
    'CanMove' => 0,
    'CanMoveDiag' => 0,
    'CanMoveMap' => 0,
    'CanMoveAbs' => 0,
    'CanMoveRel' => 0,
    'CanMoveCon' => 0,
    'CanPan' => 0,
    'CanReset' => 0,
    'CanReboot' =>  0,
    'CanSleep' => 0,
    'CanWake' => 0,
    'MinPanRange' => NULL,
    'MaxPanRange' => NULL,
    'MinPanStep' => NULL,
    'MaxPanStep' => NULL,
    'HasPanSpeed' => 0,
    'MinPanSpeed' => NULL,
    'MaxPanSpeed' => NULL,
    'HasTurboPan' => 0,
    'TurboPanSpeed' => NULL,
    'CanTilt' => 0,
    'MinTiltRange' => NULL,
    'MaxTiltRange' => NULL,
    'MinTiltStep' => NULL,
    'MaxTiltStep' => NULL,
    'HasTiltSpeed' => 0,
    'MinTiltSpeed' => NULL,
    'MaxTiltSpeed' => NULL,
    'HasTurboTilt' => 0,
    'TurboTiltSpeed' => NULL,
    'CanZoom' => 0,
    'CanZoomAbs' => 0,
    'CanZoomRel' => 0,
    'CanZoomCon' => 0,
    'MinZoomRange' => NULL,
    'MaxZoomRange' => NULL,
    'MinZoomStep' => NULL,
    'MaxZoomStep' => NULL,
    'HasZoomSpeed' => 0,
    'MinZoomSpeed' => NULL,
    'MaxZoomSpeed' => NULL,
    'CanFocus' => 0,
    'CanAutoFocus' => 0,
    'CanFocusAbs' => 0,
    'CanFocusRel' => 0,
    'CanFocusCon' => 0,
    'MinFocusRange' => NULL,
    'MaxFocusRange' => NULL,
    'MinFocusStep' => NULL,
    'MaxFocusStep' => NULL,
    'HasFocusSpeed' => 0,
    'MinFocusSpeed' => NULL,
    'MaxFocusSpeed' => NULL,
    'CanIris' => 0,
    'CanAutoIris' => 0,
    'CanIrisAbs' => 0,
    'CanIrisRel' => 0,
    'CanIrisCon' => 0,
    'MinIrisRange' => NULL,
    'MaxIrisRange' => NULL,
    'MinIrisStep' => NULL,
    'MaxIrisStep' => NULL,
    'HasIrisSpeed' => 0,
    'MinIrisSpeed' => NULL,
    'MaxIrisSpeed' => NULL, 
    'CanGain' => 0,
    'CanAutoGain' => 0,
    'CanGainAbs' => 0,
    'CanGainRel' => 0,
    'CanGainCon' => 0,
    'MinGainRange' => NULL,
    'MaxGainRange' => NULL, 
    'MinGainStep' => NULL,
    'MaxGainStep' => NULL,
    'HasGainSpeed' => 0,
    'MinGainSpeed' => NULL,
    'MaxGainSpeed' => NULL,
    'CanWhite' => 0,
    'CanAutoWhite' => 0,
    'CanWhiteAbs' => 0,
    'CanWhiteRel' => 0,
    'CanWhiteCon' => 0, 
    'MinWhiteRange' => NULL,
    'MaxWhiteRange' => NULL,
    'MinWhiteStep' => NULL,
    'MaxWhiteStep' => NULL,
    'HasWhiteSpeed' => 0, 
    'MinWhiteSpeed' => NULL,
    'MaxWhiteSpeed' => NULL,
    'HasPresets' => 0,
    'NumPresets' => 0,
    'HasHomePreset' => 0,
    'CanSetPresets' => 0,
    'Name' => 'New',
    'Type' => 'Local',
    'Protocol' => NULL
    );

  private function resolveCapabilityRoot($capability) {
    $lower = lcfirst($capability);
    $canCon = 'Can'.$capability.'Con';
    $canRel = 'Can'.$capability.'Rel';
    $canAbs = 'Can'.$capability.'Abs';

    if ($this->$canCon()) {
      return $lower.'Con';
    } else if ($this->$canRel()) {
      return $lower.'Rel';
    } else if ($this->$canAbs()) {
      return $lower.'Abs';
    }
    Error("No $lower type selected. Please select Continuous, Relative, Absolute");
    return '';
  }

  private function addCapabilityCommands(&$cmds, $capability, $actions, $extras = array()) {
    $can = 'Can'.$capability;
    if (!$this->$can()) return;

    $root = $this->resolveCapabilityRoot($capability);
    $lower = lcfirst($capability);
    $cmds[$capability.'Root'] = $root;

    foreach ($actions as $suffix) {
      $cmds[$capability.$suffix] = $root.$suffix;
    }
    foreach ($extras as $key => $value) {
      $cmds[$key] = $value;
    }
  }

  public function commands() {
    $cmds = array();

    $cmds['Wake'] = 'wake';
    $cmds['Sleep'] = 'sleep';
    $cmds['Reset'] = 'reset';
    $cmds['Reboot'] = 'reboot';

    $cmds['PresetSet'] = 'presetSet';
    $cmds['PresetGoto'] = 'presetGoto';
    $cmds['PresetHome'] = 'presetHome';

    $this->addCapabilityCommands($cmds, 'Zoom',
      array('Tele', 'Wide'),
      array('ZoomStop'=>'zoomStop', 'ZoomAuto'=>'zoomAuto', 'ZoomMan'=>'zoomMan'));

    $this->addCapabilityCommands($cmds, 'Focus',
      array('Far', 'Near'),
      array('FocusStop'=>'focusStop', 'FocusAuto'=>'focusAuto', 'FocusMan'=>'focusMan'));

    $this->addCapabilityCommands($cmds, 'Iris',
      array('Open', 'Close'),
      array('IrisStop'=>'irisStop', 'IrisAuto'=>'irisAuto', 'IrisMan'=>'irisMan'));

    $this->addCapabilityCommands($cmds, 'White',
      array('In', 'Out'),
      array('WhiteAuto'=>'whiteAuto', 'WhiteMan'=>'whiteMan'));

    $this->addCapabilityCommands($cmds, 'Gain',
      array('Up', 'Down'),
      array('GainAuto'=>'gainAuto', 'GainMan'=>'gainMan'));

    if ( $this->CanMove() ) {
      if ( $this->CanMoveCon() ) {
        $cmds['MoveRoot'] = 'moveCon';
        $cmds['Center'] = 'moveStop';
      } elseif ( $this->CanMoveRel() ) {
        $cmds['MoveRoot'] = 'moveRel';
        $cmds['Center'] = $cmds['PresetHome'];
      } elseif ( $this->CanMoveAbs() ) {
        $cmds['MoveRoot'] = 'moveAbs';
        $cmds['Center'] = $cmds['PresetHome'];
      } else {
        $cmds['MoveRoot'] = '';
        Error('No move type selected. Please select Continuous, Relative, Absolute');
      }

      foreach (array('Up','Down','Left','Right','UpLeft','UpRight','DownLeft','DownRight') as $dir) {
        $cmds['Move'.$dir] = $cmds['MoveRoot'].$dir;
      }
    }
    return $cmds;
  } // end public function commands
} // end class Control
?>
