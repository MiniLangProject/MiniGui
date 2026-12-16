// SPDX-License-Identifier: Apache-2.0
import MiniGuiLib.minigui as Gui
import std.fs as fs
import std.process as process
import std.time as time

#if TARGET_OS == "windows" or TARGET_OS == "linux"
function onDynamicTreeSelection(state, event)
  state[0] = state[0] + 1
  state[1] = event.oldValue
  state[2] = event.newValue
  return true
end function

function testEntryLength(app, window)
  field = Gui.TextBox.create(app, window, "entry-length", "A", 0, 0, 180, 30)
  Gui.Control.setVisible(field, false)
  if Gui.Control.setMaxLength(field, 4) == false then return false end if
#if TARGET_OS == "windows"
  Gui.SendMessageW(field.handle, 0x00b1, 1, 1)
  Gui.SendMessageW(field.handle, Gui.WM_CHAR, 55357, 1)
  Gui.SendMessageW(field.handle, Gui.WM_CHAR, 56960, 1)
  Gui.SendMessageW(field.handle, Gui.WM_CHAR, 66, 1)
  Gui.SendMessageW(field.handle, Gui.WM_CHAR, 67, 1)
  if Gui.Control.getText(field) != "A🚀B" then return false end if
#endif
  Gui.Control.setText(field, "Long 🚀")
  if Gui.Control.getText(field) != "Long 🚀" then return false end if
  if Gui.Control.setMaxLength(field, 2) == false then return false end if
  return Gui.Control.getText(field) == "Long 🚀"
end function

function testDynamicControls(app, window)
  tabs = Gui.TabControl.create(app, window, "dynamic-tabs", "", 0, 0, 240, 150, ["One", "Two"], 1)
  Gui.Control.setVisible(tabs, false)
  if Gui.Control.getSelectedIndex(tabs) != 1 or Gui.Control.getSelectedText(tabs) != "Two" then return false end if
  if Gui.TabControl.addTab(tabs, 0, "New") == false then return false end if
  if Gui.Control.getSelectedIndex(tabs) != 2 or Gui.Control.getSelectedText(tabs) != "Two" then return false end if
  if Gui.Control.addItem(tabs, "Last") != 3 then return false end if
  Gui.Control.setSelectedIndex(tabs, 0)
  if Gui.Control.getSelectedText(tabs) != "New" then return false end if
  list = Gui.ListBox.create(app, window, "dynamic-list", "", 0, 0, 120, 80, ["First"], 0)
  Gui.Control.setVisible(list, false)
  if Gui.Control.addItem(list, "Grüße") != 1 then return false end if
  Gui.Control.setSelectedIndex(list, 1)
  if Gui.Control.getSelectedText(list) != "Grüße" then return false end if
  if Gui.Control.findById(app, "dynamic-list") != list then return false end if
  if Gui.Control.setPosition(list, 14, 17) == false then return false end if
  if Gui.Control.setSize(list, 140, 90) == false then return false end if
  if list.x != 14 or list.y != 17 or list.width != 140 or list.height != 90 then return false end if
  first = Gui.RadioButton.create(app, window, "dynamic-radio-1", "First", 0, 0, 100, 25, false)
  second = Gui.RadioButton.create(app, window, "dynamic-radio-2", "Second", 0, 0, 100, 25, false)
  Gui.Control.setVisible(first, false)
  Gui.Control.setVisible(second, false)
  if Gui.Control.getChecked(first) or Gui.Control.getChecked(second) then return false end if
  Gui.Control.setChecked(first, true)
  Gui.Control.setChecked(second, true)
  if Gui.Control.getChecked(first) or Gui.Control.getChecked(second) == false then return false end if
  Gui.Control.setChecked(second, false)
  if Gui.Control.getChecked(second) then return false end if
  tree = Gui.TreeView.create(app, window, "dynamic-tree", "", 0, 0, 120, 80, [])
  Gui.Control.setVisible(tree, false)
  parent = Gui.Control.addTreeViewItem(tree, "Parent")
  if parent == 0 then return false end if
  child = Gui.Control.addTreeViewItemWithParent(tree, "Child", parent)
  if child == 0 then return false end if
  if Gui.Control.addTreeViewItem(tree, "Second root") == 0 then return false end if
  seen = [0, -1, ""]
  Gui.Events.bindSelectionChanged(app, tree, onDynamicTreeSelection, seen)
  Gui.Control.setSelectedIndex(tree, 1)
  if Gui.Control.getSelectedIndex(tree) != 1 or Gui.Control.getSelectedText(tree) != "Second root" then return false end if
#if TARGET_OS == "windows"
  if seen[0] != 0 then return false end if
  Gui.SendMessageW(tree.handle, Gui.TVM_SELECTITEM, Gui.TVGN_CARET, child)
  if seen[0] != 1 or seen[1] != 1 or seen[2] != "Child" or Gui.Control.getSelectedIndex(tree) != 0 then return false end if
  Gui.SendMessageW(tree.handle, Gui.TVM_SELECTITEM, Gui.TVGN_CARET, parent)
  if seen[0] != 2 or seen[1] != 0 or seen[2] != "Parent" then return false end if
#endif
  Gui.Control.setSelectedIndex(tree, -1)
  if Gui.Control.getSelectedIndex(tree) != -1 or Gui.Control.getSelectedText(tree) != "" then return false end if
  Gui.Control.setTreeItems(tree, ["Replacement"])
  Gui.Control.setSelectedIndex(tree, 0)
  if Gui.Control.getSelectedText(tree) != "Replacement" then return false end if
  rows = Gui.ListView.createColumns(app, window, "dynamic-rows", "", 0, 0, 200, 80, ["Name", "Value"], [["First", "1"], ["Second", "2"]], 0)
  Gui.Control.setVisible(rows, false)
  if Gui.Control.getSelectedIndex(rows) != 0 or Gui.Control.getSelectedText(rows) != "First\t1" then return false end if
  Gui.Control.setSelectedIndex(rows, 1)
  if Gui.Control.getSelectedIndex(rows) != 1 or Gui.Control.getSelectedText(rows) != "Second\t2" then return false end if
  Gui.Control.setCellText(rows, 1, 1, "Changed")
  if Gui.Control.getSelectedText(rows) != "Second\tChanged" then return false end if
  Gui.Control.setSelectedIndex(rows, 99)
  if Gui.Control.getSelectedIndex(rows) != -1 or Gui.Control.getSelectedText(rows) != "" then return false end if
  Gui.Control.setSelectedIndex(rows, 1)
  if Gui.Control.setColumns(rows, ["Replacement"]) == false then return false end if
  if Gui.Control.getSelectedIndex(rows) != -1 or rows.lastSelection != -1 then return false end if
  if Gui.Control.getCellText(rows, 0, 0) != "" then return false end if
  if Gui.Control.addItem(rows, "New row") != 0 then return false end if
  return Gui.Control.getCellText(rows, 0, 0) == "New row"
end function
#endif

#if TARGET_OS == "linux"
function testLayout(app, window)
  width = Gui.Window.getClientWidth(window)
  height = Gui.Window.getClientHeight(window)
  if width != 784 or height != 601 then return false end if
  panel = Gui.Panel.create(app, window, "layout-panel", "", 0, 0, 200, 100)
  Gui.Control.setVisible(panel, false)
  label = Gui.Label.create(app, panel, "layout-label", "Layout", 9, 7, 80, 18)
  Gui.Control.setLayout(panel, "fill", "left,top", 1, 1, -1, -1)
  if Gui.Application.resizeWindow(app, window, width + 101, height + 19) == false then return false end if
  if panel.width != 301 or panel.height != 119 then return false end if
  if label.x != 13 or label.y != 8 or label.width != 120 or label.height != 21 then return false end if
  Gui.Control.setBounds(label, 14, 7, 80, 30)
  if Gui.Application.resizeWindow(app, window, width, height) == false then return false end if
  return label.x == 14 and label.y == 7 and label.width == 80 and label.height == 30
end function
#endif

#if TARGET_OS == "windows" or TARGET_OS == "linux"
struct ScrollTestState
  scrollCalls,
  valueCalls,
  oldValue,
  newValue,
end struct

function onScrollTest(context, event)
  if event.eventType == "scrollChanged" then context.scrollCalls = context.scrollCalls + 1 end if
  if event.eventType == "valueChanged" then context.valueCalls = context.valueCalls + 1 end if
  context.oldValue = event.oldValue
  context.newValue = event.newValue
  return true
end function

function testScroll(app, window)
  viewer = Gui.ScrollViewer.create(app, window, "scroll-test", "", 590, 20, 160, 100, false, true)
  Gui.Label.create(app, viewer, "scroll-label", "Scrolled content", 5, 176, 120, 26)
  state = ScrollTestState(0, 0, 0, 0)
  Gui.Events.bindScrollChanged(app, viewer, onScrollTest, state)
  Gui.Events.bindValueChanged(app, viewer, onScrollTest, state)
  if Gui.Control.scrollViewerTo(app, viewer, 17) == false then return false end if
  if Gui.Control.getScrollValue(viewer) != 17 then return false end if
  if Gui.Control.setValue(viewer, 1000) == false or Gui.Control.getValue(viewer) != 110 then return false end if
  if Gui.Control.setValue(viewer, 31) == false then return false end if
  if Gui.Control.getValue(viewer) != 31 or state.scrollCalls != 0 or state.valueCalls != 0 then return false end if
  Gui.Control.setScrollSteps(viewer, 4, 18)
#if TARGET_OS == "windows"
  Gui.SendMessageW(viewer.handle, 277, 1, 0)
  if Gui.Control.getValue(viewer) != 35 or state.scrollCalls != 1 or state.valueCalls != 1 then return false end if
  if state.oldValue != 31 or state.newValue != 35 then return false end if
#endif
  slider = Gui.Slider.create(app, window, "slider-test", "", 590, 125, 160, 40, "horizontal", 0, 100, 25, 4, 18)
  if Gui.Control.getScrollValue(slider) != 25 then return false end if
  if Gui.Control.setScrollRange(slider, 30, 80) == false then return false end if
  if Gui.Control.getValue(slider) != 30 then return false end if
  if Gui.Control.setScrollValue(slider, 55) == false then return false end if
  if Gui.Control.setValueRange(slider, 10, 52) == false then return false end if
  if Gui.Control.getScrollValue(slider) != 52 then return false end if
  progress = Gui.ProgressBar.create(app, window, "progress-test", "", 590, 170, 160, 24, 0, 100, 40)
  if Gui.Control.setRange(progress, 10, 80) == false or Gui.Control.getValue(progress) != 40 then return false end if
  if Gui.Control.setRange(progress, 60, 90) == false or Gui.Control.getValue(progress) != 60 then return false end if
  horizontal = Gui.ScrollViewer.create(app, window, "horizontal-scroll-test", "", 590, 200, 160, 100, true, false)
  Gui.Label.create(app, horizontal, "horizontal-scroll-label", "Scrolled content", 176, 5, 120, 26)
  if Gui.Control.setValue(horizontal, 1000) == false or Gui.Control.getValue(horizontal) != 144 then return false end if
  if Gui.Control.scrollViewerTo(app, horizontal, 17) == false or Gui.Control.getValue(horizontal) != 17 then return false end if
#if TARGET_OS == "windows"
  state = ScrollTestState(0, 0, 0, 0)
  Gui.Events.bindScrollChanged(app, horizontal, onScrollTest, state)
  Gui.SendMessageW(horizontal.handle, 276, 1, 0)
  if Gui.Control.getValue(horizontal) != 18 or state.scrollCalls != 1 then return false end if
  if state.oldValue != 17 or state.newValue != 18 then return false end if
#endif
  return true
end function
#endif

#if TARGET_OS == "windows" or TARGET_OS == "linux"
function onLoadTest(count, event)
  if event.eventType == "load" and event.sender.id == "load-test" then
    count[0] = count[0] + 1
  end if
  return true
end function

#if TARGET_OS == "windows"
function recordNumericEvent(trace, event)
  trace[0] = trace[0] + event.eventType + ":" + typeof(event.oldValue) + ":" + event.oldValue + ":" + event.newValue + "|"
  return true
end function

function testWindowsNumericEvents(app, window)
  number = Gui.NumberBox.create(app, window, "number-events", "", 140, 50, 80, 25, 0, 100, 5, 1)
  spin = Gui.SpinBox.create(app, window, "spin-events", "", 140, 83, 80, 25, 0, 100, 5, 3)
  trace = [""]
  Gui.Events.bindValueChanged(app, number, recordNumericEvent, trace)
  Gui.Events.bindTextChanged(app, number, recordNumericEvent, trace)
  Gui.Events.bindChanged(app, number, recordNumericEvent, trace)
  emSetSel = 177
  Gui.SendMessageW(number.handle, emSetSel, 0, 0)
  Gui.SendMessageW(number.handle, Gui.WM_CHAR, 48, 0)
  if trace[0] != "textChanged:string:5:05|changed:string:5:05|" then return false end if
  trace[0] = ""
  Gui.SendMessageW(number.handle, emSetSel, 0, 0)
  Gui.SendMessageW(number.handle, Gui.WM_CHAR, 49, 0)
  if trace[0] != "textChanged:string:05:105|changed:string:05:105|valueChanged:int:5:105|" then return false end if
  trace[0] = ""
  Gui.Events.bindTextChanged(app, spin, recordNumericEvent, trace)
  Gui.Events.bindValueChanged(app, spin, recordNumericEvent, trace)
  Gui.Control.setValue(spin, 8)
  if trace[0] != "" then return false end if
  notification = bytes(32, 0)
  Gui._writePtrLE(notification, 0, spin.baseClientHeight)
  Gui._writeU32LE(notification, 16, Gui.UDN_DELTAPOS)
  Gui._writeU32LE(notification, 24, 8)
  Gui._writeU32LE(notification, 28, 1)
  result = Gui.SendMessageW(window.handle, Gui.WM_NOTIFY, spin.baseClientWidth, nativeBytesPtr(notification))
  if result != 1 or Gui.Control.getValue(spin) != 11 or trace[0] != "textChanged:string:8:11|valueChanged:int:8:11|" then return false end if
  trace[0] = ""
  Gui.SendMessageW(spin.handle, Gui.WM_KEYDOWN, 38, 0) // VK_UP
  if Gui.Control.getValue(spin) != 14 or trace[0] != "textChanged:string:11:14|valueChanged:int:11:14|" then return false end if
  trace[0] = ""
  Gui.SendMessageW(spin.handle, Gui.WM_KEYDOWN, 40, 0) // VK_DOWN
  return Gui.Control.getValue(spin) == 11 and trace[0] == "textChanged:string:14:11|valueChanged:int:14:11|"
end function

function recordInputEvent(trace, event)
  trace[0] = trace[0] + event.eventType + ":" + event.newValue + "|"
  if event.eventType == "validating" and event.newValue == "blocked" then event.cancel = true end if
  return true
end function

function testWindowsInputCallbacks(app, window)
  input = Gui.TextBox.create(app, window, "submit-test", "blocked", 10, 118, 130, 25)
  trace = [""]
  Gui.Events.bindValidating(app, input, recordInputEvent, trace)
  Gui.Events.bindValidated(app, input, recordInputEvent, trace)
  Gui.Events.bindSubmit(app, input, recordInputEvent, trace)
  Gui.SendMessageW(input.handle, Gui.WM_KEYDOWN, Gui.VK_RETURN, 0)
  if trace[0] != "validating:blocked|" then return false end if
  Gui.Control.setText(input, "valid")
  Gui.SendMessageW(input.handle, Gui.WM_KEYDOWN, Gui.VK_RETURN, 0)
  return trace[0] == "validating:blocked|validating:valid|validated:valid|submit:valid|"
end function

function testWindowsEditableComboEvents(app, window)
  combo = Gui.EditableComboBox.create(app, window, "edit-combo", "", 140, 112, 80, 120, ["First", "Second"], 0)
  trace = [""]
  Gui.Events.bindFocus(app, combo, recordInputEvent, trace)
  Gui.Events.bindBlur(app, combo, recordInputEvent, trace)
  Gui.Events.bindTextChanged(app, combo, recordInputEvent, trace)
  Gui.Events.bindChanged(app, combo, recordInputEvent, trace)
  Gui.Events.bindValidating(app, combo, recordInputEvent, trace)
  Gui.Events.bindValidated(app, combo, recordInputEvent, trace)
  Gui.Events.bindSubmit(app, combo, recordInputEvent, trace)
  Gui.Control.setSelectedIndex(combo, 1)
  if trace[0] != "" or Gui.Control.focus(combo) == false then return false end if
  edit = Gui.GetFocus()
  Gui.SendMessageW(edit, 177, 6, 6) // EM_SETSEL
  Gui.SendMessageW(edit, Gui.WM_CHAR, 33, 0)
  message = bytes(48, 0)
  Gui._writePtrLE(message, 0, edit)
  Gui._writeU32LE(message, 8, Gui.WM_KEYDOWN)
  Gui._writePtrLE(message, 16, Gui.VK_RETURN)
  Gui._dispatchWindowMessage(app, message)
  Gui.Control.focus(Gui.Control.findById(app, "submit-test"))
  return trace[0] == "focus:true|textChanged:Second!|changed:Second!|validating:Second!|validated:Second!|submit:Second!|blur:true|validating:Second!|validated:Second!|"
end function

function testWindowsTabsWithoutBindings(app, window)
  tabs = Gui.TabControl.create(app, window, "tabs-unbound", "", 0, 0, 220, 100, ["One", "Two"], 0)
  first = Gui.Panel.createTabPage(app, tabs, "page-one", "", 0, 30, 210, 60)
  second = Gui.Panel.createTabPage(app, tabs, "page-two", "", 0, 30, 210, 60)
  Gui.Control.updateTabPages(app, tabs)
  if Gui.IsWindowVisible(first.handle) == false or Gui.IsWindowVisible(second.handle) then return false end if
  Gui.SendMessageW(tabs.handle, Gui.TCM_SETCURSEL, 1, 0)
  notification = bytes(24, 0)
  Gui._writePtrLE(notification, 0, tabs.handle)
  Gui._writeU32LE(notification, 16, Gui.TCN_SELCHANGE)
  Gui.SendMessageW(window.handle, Gui.WM_NOTIFY, tabs.nativeId, nativeBytesPtr(notification))
  return Gui.IsWindowVisible(second.handle) and Gui.IsWindowVisible(first.handle) == false
end function

function testWindowsTabOrder(app, window)
  first = Gui.Button.create(app, window, "tab-first", "First", 10, 52, 70, 26)
  second = Gui.TextBox.create(app, window, "tab-second", "Second", 85, 52, 75, 26)
  panel = Gui.Panel.create(app, window, "tab-panel", "", 10, 83, 150, 32)
  third = Gui.Button.create(app, panel, "tab-third", "Nested", 0, 0, 80, 24)
  if Gui.Control.setTabIndex(first, 2) == false then return false end if
  if Gui.Control.setTabIndex(second, 1) == false then return false end if
  if Gui.Control.focus(second) == false then return false end if
  Gui.SendMessageW(second.handle, 256, 9, 0)
  if Gui.GetFocus() != first.handle then return false end if
  Gui.SendMessageW(first.handle, 256, 9, 0)
  if Gui.GetFocus() != third.handle then return false end if
  if Gui._moveTabFocus(app, third.handle, true) == false then return false end if
  if Gui.GetFocus() != first.handle then return false end if
  Gui.Control.setEnabled(third, false)
  Gui.SendMessageW(first.handle, 256, 9, 0)
  return Gui.GetFocus() == second.handle
end function
#endif

function testWindowLoadAndImage(app)
  window = Gui.Window.create(app, "load-test", "Load and image regression", 240, 160)
  first = [0]
  second = [0]
  Gui.Events.bindLoad(app, window, onLoadTest, first)
  Gui.Events.bindLoad(app, window, onLoadTest, second)
  if first[0] != 0 or second[0] != 0 then return false end if
  Gui.Window.show(window)
  Gui.Window.show(window)
  if first[0] != 2 or second[0] != 2 then return false end if
#if TARGET_OS == "windows"
  if testWindowsTabOrder(app, window) == false then return false end if
  if testWindowsInputCallbacks(app, window) == false then return false end if
  if testWindowsNumericEvents(app, window) == false then return false end if
  if testWindowsEditableComboEvents(app, window) == false then return false end if
  if testWindowsTabsWithoutBindings(app, window) == false then return false end if
#endif

  // An opaque 1x1 PNG verifies that both targets decode the same source format.
  png = [137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82,
         0, 0, 0, 1, 0, 0, 0, 1, 8, 6, 0, 0, 0, 31, 21, 196, 137,
         0, 0, 0, 13, 73, 68, 65, 84, 120, 156, 99, 144, 152, 224, 241, 31,
         0, 3, 164, 1, 240, 105, 62, 139, 53, 0, 0, 0, 0, 73, 69, 78, 68,
         174, 66, 96, 130]
  data = bytes(len(png), 0)
  for i = 0 to len(png) - 1
    data[i] = png[i]
  end for
  path = "minigui-image-smoke-" + process.id() + ".png"
  written = fs.writeAllBytes(path, data)
  if typeof(written) == "error" then return false end if
  image = Gui.Image.create(app, window, "image-test", "Image fallback", 10, 10, 80, 30, "", "none")
  decoded = Gui.Control.setImageSource(image, path)
  removed = fs.delete(path)
  cleared = Gui.Control.setSource(image, "")
  label = Gui.Control.getText(image)
#if TARGET_OS == "windows"
  clicks = [""]
  Gui.Events.bindClick(app, image, recordInputEvent, clicks)
  Gui.Events.bindClicked(app, image, recordInputEvent, clicks)
  Gui.SendMessageW(image.handle, Gui.WM_LBUTTONUP, 0, (5 << 16) | 5)
  if clicks[0] != "click:true|clicked:true|" then return false end if
#endif
  Gui.Window.close(window)
  return decoded and removed and cleared and label == "Image fallback"
end function
#endif

#if TARGET_OS == "windows" or TARGET_OS == "linux"
function onPickerChange(count, event)
  count[0] = count[0] + 1
  return true
end function

function testPickers(app, window)
  date = Gui.DatePicker.create(app, window, "date-test", "2024-02-29", 0, 0, 150, 26)
  dateTime = Gui.DateTimePicker.create(app, window, "date-time-test", "2024-02-29 12:34:56", 0, 0, 190, 26)
  clock = Gui.TimePicker.create(app, window, "time-test", "23:59:58", 0, 0, 120, 26)
  calendar = Gui.Calendar.create(app, window, "calendar-test", "2024-02-29", 0, 0, 220, 180)
  pickers = [date, dateTime, clock, calendar]
  initial = ["2024-02-29", "2024-02-29 12:34:56", "23:59:58", "2024-02-29"]
  valid = ["2025-03-19", "2025-03-19 20:39:05", "00:01:02", "2025-03-19"]
  invalid = ["2025-02-29", "2025-03-19 24:00:00", "12:60:00", "2025-13-19"]
  count = [0]
  for i = 0 to 3
    picker = pickers[i]
    Gui.Control.setVisible(picker, false)
    if Gui.Control.getText(picker) != initial[i] then return false end if
    Gui.Events.bindTextChanged(app, picker, onPickerChange, count)
    if Gui.Control.setText(picker, valid[i]) == false then return false end if
    if Gui.Control.setText(picker, invalid[i]) != false then return false end if
    if Gui.Control.getText(picker) != valid[i] then return false end if
  end for
  while Gui.Application.pump(app, false)
  end while
  return count[0] == 0
end function
#endif

function main(args)
  app = Gui.Application.create()
  if typeof(app) == "error" then print app.message; return 1 end if
  window = Gui.Window.create(app, "main", "MiniGui cross-platform smoke", 800, 640)
#if TARGET_OS == "windows" or TARGET_OS == "linux"
  if testPickers(app, window) == false then print "Date and time picker setup failed"; return 16 end if
#endif
#if TARGET_OS != "minux"
  if testDynamicControls(app, window) == false then print "Dynamic control API parity failed"; return 13 end if
  if testEntryLength(app, window) == false then print "Entry edit length contract diverged"; return 17 end if
#endif
#if TARGET_OS == "windows" or TARGET_OS == "linux"
  if testWindowLoadAndImage(app) == false then print "Window load or image source contract diverged"; return 12 end if
#endif
#if TARGET_OS == "linux"
  if testLayout(app, window) == false then print "Linux client geometry or nested layout failed"; return 10 end if
#endif
#if TARGET_OS == "windows" or TARGET_OS == "linux"
  if testScroll(app, window) == false then print "Scroll positions or callbacks diverged"; return 11 end if
#endif
  rich = Gui.RichTextBox.create(app, window, "rich", "Grüße 🚀", 10, 10, 300, 90)
  if Gui.Control.getText(rich) != "Grüße 🚀" then return 2 end if
  Gui.Control.setText(rich, "Hello MiniGui")
  if Gui.Control.getText(rich) != "Hello MiniGui" then return 3 end if
  if Gui.RichTextBox.formatRange(rich, 0, 5, "#cc0000", true, false) == 0 then return 4 end if
  editor = Gui.CodeEditor.create(app, window, "editor", "print 42", 10, 110, 300, 100)
  Gui.CodeEditor.setLanguage(editor, "python")
  Gui.Control.setReadOnly(editor, true)
  grid = Gui.PropertyGrid.create(app, window, "properties", "", 10, 220, 300, 100, [["Name", "Ada"], ["Age", "36"]])
  if Gui.PropertyGrid.getValue(grid, 0) != "Ada" then return 5 end if
  Gui.PropertyGrid.setValue(grid, 0, "Grace")
  if Gui.PropertyGrid.getValue(grid, 0) != "Grace" then return 6 end if
  dialog = Gui.Dialog.createInput(app, "input-dialog", "Input", "Name", "Ada", 420)
  Gui.Dialog.setValue(dialog, "Grace")
  if Gui.Dialog.getValue(dialog) != "Grace" then return 8 end if
  Gui.Dialog.close(dialog, "ok")
  if Gui.Dialog.getResult(dialog) != "ok" then return 9 end if
  canvas = Gui.DrawingCanvas.create(app, window, "canvas", "", 330, 10, 220, 120)
  Gui.DrawingCanvas.fillRect(canvas, 0, 0, 100, 80, "#336699")
  Gui.DrawingCanvas.line(canvas, 0, 0, 200, 100, "#ffffff")
  Gui.DrawingCanvas.drawText(canvas, 10, 100, "Canvas", "#000000")
  chart = Gui.Chart.create(app, window, "chart", "", 330, 140, 220, 150)
  Gui.Chart.setValues(chart, [10, 30, 20, 50], "bar", "#3867d6")
  browser = Gui.WebView.create(app, window, "browser", "", 10, 340, 740, 250)
  Gui.WebView.loadHtml(browser, "<!doctype html><html><body><h1>MiniGui</h1><p>Embedded browser test.</p></body></html>")
  tray = Gui.TrayIcon.create(app, window, "tray", "MiniGui test", 0, 0, 1, 1)
  Gui.TrayIcon.setItems(tray, ["Show", "Exit"])
  Gui.Window.show(window)
  ready = false
  for i = 0 to 499
    for j = 0 to 9
      Gui.Application.pump(app, false)
    end for
    if Gui.WebView.getStatus(browser) == 1 then ready = true; break end if
    time.sleep(20)
  end for
  Gui.Application.dispose(app)
  if ready == false then print "Embedded browser did not become ready"; return 7 end if
  print "PASS: rich text, editor, property grid, canvas, chart, tray, embedded browser"
  return 0
end function
