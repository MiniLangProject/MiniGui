import MiniGuiLib.minigui as MiniGui

extern function GetCurrentProcess() from "kernel32.dll" returns ptr
extern function GetGuiResources(process as ptr, flags as u32) from "user32.dll" returns u32
extern function GetObjectW(handle as ptr, size as i32, object as bytes) from "gdi32.dll" returns i32
extern function GetDC(hwnd as ptr) from "user32.dll" returns ptr
extern function ReleaseDC(hwnd as ptr, dc as ptr) from "user32.dll" returns i32
extern function CreateCompatibleDC(dc as ptr) from "gdi32.dll" returns ptr
extern function DeleteDC(dc as ptr) from "gdi32.dll" returns i32
extern function CreateCompatibleBitmap(dc as ptr, width as i32, height as i32) from "gdi32.dll" returns ptr
extern function SelectObject(dc as ptr, object as ptr) from "gdi32.dll" returns ptr
extern function GetPixel(dc as ptr, x as i32, y as i32) from "gdi32.dll" returns u32

function fontWeight(control)
  font = MiniGui.SendMessageW(control.handle, 49, 0, 0)
  data = bytes(92, 0)
  if GetObjectW(font, 92, data) != 92 then return -1 end if
  return MiniGui._readI32LE(data, 16)
end function

function framePixel(control, x, y)
  screen = GetDC(control.handle)
  memory = CreateCompatibleDC(screen)
  bitmap = CreateCompatibleBitmap(screen, control.width, control.height)
  previous = SelectObject(memory, bitmap)
  MiniGui.SendMessageW(control.handle, 792, memory, 4)
  color = GetPixel(memory, x, y)
  SelectObject(memory, previous)
  MiniGui.DeleteObject(bitmap)
  DeleteDC(memory)
  ReleaseDC(control.handle, screen)
  return color
end function

function testStyles()
  app = MiniGui.Application.create()
  window = MiniGui.Window.create(app, "styleWindow", "Style smoke", 120, 100)
  styled = MiniGui.Label.create(app, window, "styledLabel", "", 10, 10, 40, 30)
  if MiniGui.Control.setFont(styled, "Segoe UI", 13, "bold") == false then return 9 end if
  if fontWeight(styled) != 700 then return 10 end if
  if MiniGui.Control.setBorder(styled, "#123456", 2) == false then return 11 end if
  if framePixel(styled, 0, 0) != 0x563412 then return 12 end if
  if framePixel(styled, 20, 15) == 0x563412 then return 13 end if
  process = GetCurrentProcess()
  beforeStyles = GetGuiResources(process, 0)
  for i = 0 to 63
    if MiniGui.Control.setBorder(styled, "#abcdef", 1) == false then return 14 end if
    if MiniGui.Control.setFont(styled, "Segoe UI", 12, "600") == false then return 15 end if
  end for
  if GetGuiResources(process, 0) > beforeStyles + 2 then return 16 end if
  if fontWeight(styled) != 600 then return 17 end if
  if framePixel(styled, 0, 0) != 0xefcdab then return 18 end if
  if MiniGui.Control.setBorder(styled, "", 0) == false then return 19 end if
  if framePixel(styled, 0, 0) == 0xefcdab then return 20 end if
  if MiniGui.Control.setFont(styled, "Segoe UI", 12, "normal") == false then return 22 end if
  if fontWeight(styled) != 400 then return 23 end if
  font = MiniGui.SendMessageW(styled.handle, 49, 0, 0)
  if MiniGui.Control.destroyTree(app, styled) == false then return 21 end if
  fontData = bytes(92, 0)
  if GetObjectW(font, 92, fontData) != 0 then return 24 end if
  MiniGui.Application.dispose(app)
  return 0
end function

function main(args)
  sample = "Grüße aus 東京 🚀"
  encoded = MiniGui._utf16Z(sample)
  if decode16Z(encoded) != sample then return 1 end if

  app = MiniGui.Application.create()
  window = MiniGui.Window.create(app, "resourceWindow", "Resource smoke", 320, 180)
  label = MiniGui.Label.create(app, window, "resourceLabel", sample, 10, 10, 200, 24)
  process = GetCurrentProcess()
  before = GetGuiResources(process, 0)
  beforeUser = GetGuiResources(process, 1)

  // Replacing a background color must replace, not accumulate, GDI brushes.
  for i = 0 to 255
    if (i & 1) == 0 then
      if MiniGui.Control.setBackground(label, "#336699") == false then return 2 end if
    else
      if MiniGui.Control.setBackground(label, "#663399") == false then return 3 end if
    end if
  end for
  afterUpdates = GetGuiResources(process, 0)
  if afterUpdates > before + 4 then return 4 end if

  // Updating one control's tooltip must not leave a hidden tooltip window
  // behind for every previous value.
  for tooltipIndex = 0 to 63
    if MiniGui.Control.setTooltip(label, "Tooltip " + tooltipIndex) == false then return 5 end if
  end for
  afterTooltips = GetGuiResources(process, 1)
  if afterTooltips > beforeUser + 4 then return 6 end if

  MiniGui._releaseRuntimeResources()
  afterRelease = GetGuiResources(process, 0)
  if afterRelease > before + 2 then return 7 end if
  afterTooltipRelease = GetGuiResources(process, 1)
  if afterTooltipRelease > beforeUser + 2 then return 8 end if
  MiniGui.DestroyWindow(window.handle)
  return testStyles()
end function
