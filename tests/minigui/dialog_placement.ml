// SPDX-License-Identifier: Apache-2.0
import MiniGuiLib.minigui as Gui

#if TARGET_OS == "windows"
function checkFrame(dialog)
  frame = bytes(16, 0)
  info = bytes(40, 0)
  info[0] = 40
  monitor = Gui.MonitorFromWindow(dialog.app.startupWindow.handle, 2)
  if not Gui.GetWindowRect(dialog.window.handle, frame) or not Gui.GetMonitorInfoW(monitor, info) then
    return error(9001, "Could not read the dialog bounds")
  end if
  for axis = 0 to 1
    i = axis * 4
    first = Gui._readS32LE(frame, i)
    last = Gui._readS32LE(frame, i + 8)
    delta = first + last - Gui._readS32LE(info, i + 4) - Gui._readS32LE(info, i + 12)
    if delta < -1 or delta > 1 then return error(9002, "Dialog missed the monitor centre") end if
  end for
  return Gui.Dialog.close(dialog, "ok")
end function
#endif

function main(args)
#if TARGET_OS == "windows"
  // A maximized frame can extend past both edges of the primary work area.
  frame = bytes(4, 255)
  frame[0] = 248
  if Gui._centerCoordinate(Gui._readS32LE(frame, 0), 2568, 600, 0, 2560) != 980 then return 1 end if
  if Gui._centerCoordinate(-1920, 0, 600, -1920, 0) != -1260 then return 2 end if
  if Gui._centerCoordinate(-1080, 0, 1020, -1080, -48) != -1068 then return 3 end if
  if Gui._centerCoordinate(0, 720, 880, 32, 720) != 32 then return 4 end if

  app = Gui.Application.create()
  owner = Gui.Window.create(app, "owner", "Placement", 480, 320, false, false, 40, 80)
  Gui.Application.setStartupWindow(app, owner)
  Gui.Application.setCenterDialogsOnScreen(app, true)
  Gui.Window.show(owner)
  dialog = Gui.Dialog.createCustom(app, "dialog", "Centred", 321, 220, true, true)
  if Gui.Dialog.showModal(dialog, owner, checkFrame, dialog) != "ok" then return 5 end if
  Gui.ShowWindow(owner.handle, 3) // SW_MAXIMIZE
  if Gui.Dialog.showModal(dialog, owner, checkFrame, dialog) != "ok" then return 6 end if
  Gui.Dialog.disposeCustom(dialog)
  Gui.Application.dispose(app)
  print "Dialog placement passed"
#endif
  return 0
end function
