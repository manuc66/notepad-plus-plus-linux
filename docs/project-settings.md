# Project Settings (`.npp-project.json`)

> **Linux-only fork notice:** This repository and its releases target Linux only. For the original Windows Notepad++ application, visit [notepad-plus-plus.org](https://notepad-plus-plus.org/).

Use `.npp-project.json` in your project root to define project-local language and formatter behavior.

## Supported keys

- `languageOverrides` (`object<string,string>`)
  - key: file name (`Jenkinsfile`) or extension (`.tpl` / `*.tpl`)
  - value: lexer name (`bash`, `python`, `markdown`, `xml`, `cpp`, `json`, `yaml`, `sql`, `null`)
- `formatterDefaultProfile` (`string`)
  - `auto`, `builtin`, `extension`, or `extension:<id>`
- `formatterProfileOverrides` (`object<string,string>`)
  - per-language formatter profile override
- `formatterSettingsFile` (`string`)
  - relative or absolute path
  - exposed to formatter args as `${formatterSettingsFile}`

## Example

```json
{
  "languageOverrides": {
    "*.tpl": "xml",
    "Jenkinsfile": "bash"
  },
  "formatterDefaultProfile": "auto",
  "formatterProfileOverrides": {
    "python": "extension:ross.sample.python-formatter",
    "json": "builtin"
  },
  "formatterSettingsFile": ".formatterrc.json"
}
```

## Notes

- Project settings are additive to global Preferences.
- Project formatter overrides are evaluated before global formatter overrides.
- If a key is invalid, it is ignored and global settings continue to apply.
