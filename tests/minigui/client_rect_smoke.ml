import MiniGuiLib.minigui as MiniGui

function main(args)
  app = MiniGui.Application.create()
  win = MiniGui.Window.create(app, "mainWindow", "MiniGui Client Rect Smoke", 320, 220)
  button = MiniGui.Button.create(app, win, "button", "Button", 10, 10, 100, 30)

  oldWidth = MiniGui.Window.getClientWidth(win)
  oldHeight = MiniGui.Window.getClientHeight(win)
  if not MiniGui.Application.resizeWindow(app, win, 2 * oldWidth, 2 * oldHeight) then return 1 end if
  if button.width != 200 or button.height != 60 then return 2 end if
  if MiniGui.Window.getClientWidth(win) != oldWidth or MiniGui.Window.getClientHeight(win) != oldHeight then return 3 end if
  if MiniGui.Application.pollResize(app) == false then return 1 end if
  if win.width != oldWidth or win.height != oldHeight then return 4 end if
  if button.width != 100 or button.height != 30 then return 5 end if

  MiniGui.Application.dispose(app)
  print "PASS: native client rectangle polling restores layout"
  return 0
end function
