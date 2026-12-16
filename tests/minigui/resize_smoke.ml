import MiniGuiLib.minigui as MiniGui
import std.time as time

struct ResizeState
  calls,
  before,
  after,
end struct

function onResize(state, event)
  state.calls = state.calls + 1
  state.before = event.oldValue
  state.after = event.newValue
  return true
end function

function waitForClient(app, window, width, height)
  for i = 0 to 399
    if window.width == width and window.height == height and MiniGui.Window.getClientWidth(window) == width and MiniGui.Window.getClientHeight(window) == height then return true end if
    if not MiniGui.Application.pump(app, false) then time.sleep(5) end if
  end for
  return false
end function

function main(args)
  app = MiniGui.Application.create()
  tool = MiniGui.Window.create(app, "toolWindow", "Tool window", 140, 80, true, true, 73, 91)
  if app.startupWindow is void == false then return 40 end if
  if tool.x != 73 or tool.y != 91 then return 41 end if
  if not MiniGui.Window.show(tool) or not waitForClient(app, tool, 140, 80) then return 42 end if
  if not MiniGui.Control.setSize(tool, 210, 130) or not waitForClient(app, tool, 210, 130) then return 43 end if
  if not MiniGui.Control.setPosition(tool, 117, 129) or not waitForClient(app, tool, 210, 130) then return 44 end if
  frameWidth = 400
  frameHeight = 320
  win = MiniGui.Window.create(app, "mainWindow", "MiniGui Resize Smoke", frameWidth, frameHeight)
  if not MiniGui.Window.close(tool) or app.startupWindow != win then return 45 end if
  baseWidth = MiniGui.Window.getClientWidth(win)
  baseHeight = MiniGui.Window.getClientHeight(win)
  button = MiniGui.Button.create(app, win, "resizeButton", "Resize", 10, 20, 100, 30)
  panel = MiniGui.Panel.create(app, win, "resizePanel", "", 20, 60, 160, 50)
  label = MiniGui.Label.create(app, panel, "resizeLabel", "Inside", 8, 10, 80, 20)
  nestedAnchor = MiniGui.Label.create(app, panel, "nestedAnchor", "Anchored", 8, 10, 80, 20)
  fixed = MiniGui.Button.create(app, win, "fixedButton", "Fixed", 24, 14, 60, 24)
  rightAnchored = MiniGui.Button.create(app, win, "rightButton", "Right", 140, 14, 40, 24)
  fillBox = MiniGui.TextBox.create(app, win, "fillBox", "Fill", 12, 112, 120, 24)
  anchoredBox = MiniGui.TextBox.create(app, win, "anchoredBox", "Anchor", 12, 142, 120, 24)
  otherWindow = MiniGui.Window.create(app, "otherWindow", "Independent window", 240, 180)
  otherButton = MiniGui.Button.create(app, otherWindow, "otherButton", "Unaffected", 7, 9, 70, 20)
  resize = ResizeState(0, [], [])
  MiniGui.Events.bindResized(app, win, onResize, resize)

  if MiniGui.Control.setLayout(fixed, "none", "left,top", -1, -1, -1, -1) == false then return 20 end if
  if MiniGui.Control.setLayout(rightAnchored, "anchor", "right,top", -1, -1, -1, -1) == false then return 21 end if
  if MiniGui.Control.setLayout(fillBox, "fill", "left,top", 80, -1, 220, -1) == false then return 22 end if
  if MiniGui.Control.setLayout(anchoredBox, "anchor", "left,top,right", 80, -1, 170, -1) == false then return 23 end if
  if MiniGui.Control.setLayout(nestedAnchor, "anchor", "left,right,bottom", -1, -1, 120, -1) == false then return 28 end if

  if button.x != 10 or button.y != 20 then return 1 end if
  if button.width != 100 or button.height != 30 then return 2 end if

  MiniGui.Window.show(win)
  if not waitForClient(app, win, baseWidth, baseHeight) then return 14 end if
  if not MiniGui.Control.setBounds(win, 100, 100, frameWidth + baseWidth, frameHeight + baseHeight) then return 3 end if
  if not waitForClient(app, win, 2 * baseWidth, 2 * baseHeight) then return 15 end if
  if resize.calls != 1 then return 16 end if
  if resize.before[0] != baseWidth or resize.before[1] != baseHeight then return 17 end if
  if resize.after[0] != 2 * baseWidth or resize.after[1] != 2 * baseHeight then return 18 end if
  if button.x != 20 or button.y != 40 then return 4 end if
  if button.width != 200 or button.height != 60 then return 5 end if
  if panel.x != 40 or panel.y != 120 then return 6 end if
  if panel.width != 320 or panel.height != 100 then return 7 end if
  if label.x != 16 or label.y != 20 then return 8 end if
  if label.width != 160 or label.height != 40 then return 9 end if
  if nestedAnchor.x != 8 or nestedAnchor.y != 60 or nestedAnchor.width != 120 or nestedAnchor.height != 20 then return 29 end if
  if fixed.x != 24 or fixed.y != 14 or fixed.width != 60 or fixed.height != 24 then return 24 end if
  if rightAnchored.x != 140 + baseWidth or rightAnchored.y != 14 or rightAnchored.width != 40 then return 25 end if
  if fillBox.width != 220 then return 26 end if
  if anchoredBox.width != 170 then return 27 end if
  if otherButton.x != 7 or otherButton.y != 9 or otherButton.width != 70 or otherButton.height != 20 then return 30 end if

  if MiniGui.Control.setBounds(button, 30, 30, 50, 20) == false then return 10 end if
  if not MiniGui.Control.setBounds(win, 100, 100, frameWidth, frameHeight) then return 11 end if
  if not waitForClient(app, win, baseWidth, baseHeight) then return 19 end if
  if button.x != 30 or button.y != 30 then return 12 end if
  if button.width != 50 or button.height != 20 then return 13 end if
  if resize.calls != 2 then return 31 end if
  if not MiniGui.Control.setPosition(win, 120, 120) then return 32 end if
  if not waitForClient(app, win, baseWidth, baseHeight) then return 33 end if
  if resize.calls != 2 then return 34 end if

  viewer = MiniGui.ScrollViewer.create(app, win, "viewer", "", 0, 170, 100, 100, false, true)
  child = MiniGui.Label.create(app, viewer, "scrollChild", "Content", 0, 180, 90, 20)
  if not MiniGui.Control.setValue(viewer, 1000) or MiniGui.Control.getValue(viewer) != 108 then return 35 end if
  if not MiniGui.Control.setBounds(viewer, 0, 170, 100, 120) then return 36 end if
  if not MiniGui.Control.setValue(viewer, 1000) or MiniGui.Control.getValue(viewer) != 88 then return 37 end if
  if not MiniGui.Control.setBounds(child, 0, 230, 90, 25) then return 38 end if
  if not MiniGui.Control.setValue(viewer, 1000) or MiniGui.Control.getValue(viewer) != 143 then return 39 end if
  MiniGui.Application.dispose(app)
  print "PASS: native client resize, scoped layout, anchoring and scroll extents"
  return 0
end function
