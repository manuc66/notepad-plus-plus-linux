#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

#include <QJsonObject>
#include <QMainWindow>
#include <QString>

#include "LinuxDiagnosticsService.h"
#include "LinuxExtensionService.h"
#include "TabBarDoubleClickController.h"
#include "LinuxFileSystemService.h"
#include "LinuxLspClientService.h"
#include "LinuxPathService.h"
#include "LinuxProcessService.h"

class QAction;
class QCloseEvent;
class QDockWidget;
class QEvent;
class QFileSystemModel;
class QLabel;
class QMenu;
class QModelIndex;
class QPoint;
class QProcess;
class QSplitter;
class QTabWidget;
class QTimer;
class QTreeView;
class QWidget;
class ScintillaEditBase;

class MainWindow final : public QMainWindow {
	Q_OBJECT

public:
	explicit MainWindow(bool safeModeNoExtensions = false, QWidget *parent = nullptr);
	~MainWindow() override = default;
	bool OpenPathFromCli(const QString &path);
	bool OpenMostRecentFileFromSession();

protected:
	void closeEvent(QCloseEvent *event) override;
	bool eventFilter(QObject *watched, QEvent *event) override;

private:
	enum class TextEncoding {
		kUtf8 = 0,
		kUtf8Bom,
		kUtf16Le,
		kUtf16Be,
		kLocal8Bit,
	};

	struct EditorState {
		std::string filePathUtf8;
		bool dirty = false;
		TextEncoding encoding = TextEncoding::kUtf8;
		int eolMode = 2;
		std::string lexerName;
		bool lexerManualLock = false;
		double lexerConfidence = 0.0;
		std::string lexerReason;
	};

	struct SavedSearchProfile {
		std::string name;
		std::string needleUtf8;
		std::string replacementUtf8;
		std::string scopePathUtf8;
		std::string includeGlobsCsv = "*";
		bool matchCase = false;
		bool groupByFile = true;
	};

	struct EditorSettings {
		int tabWidth = 4;
		bool wrapEnabled = false;
		bool showLineNumbers = true;
		bool autoDetectLanguage = true;
		bool autoCloseHtmlTags = true;
		bool autoCloseDelimiters = true;
		bool statusWidgetEncoding = true;
		bool statusWidgetEol = true;
		bool statusWidgetLanguage = true;
		bool statusWidgetDiagnostics = true;
		bool statusWidgetFormatter = true;
		bool formatOnSaveEnabled = false;
		std::vector<std::string> formatOnSaveLanguages;
		std::string formatterDefaultProfile = "auto";
		std::map<std::string, std::string> formatterProfilesByLanguage;
		int formatterTimeoutMs = 15000;
		int formatterRetryCount = 1;
		std::string foldMode = "syntax";
		int splitViewMode = 0;
		bool minimapEnabled = false;
		bool restoreSessionOnStartup = true;
		bool usePerProjectSessionStorage = false;
		std::string lastProjectSessionRootUtf8;
		bool autoSaveOnFocusLost = false;
		bool autoSaveOnInterval = false;
		bool autoSaveBeforeRun = false;
		int autoSaveIntervalSeconds = 30;
		bool extensionGuardrailsEnabled = true;
		int extensionStartupBudgetMs = 1200;
		int extensionPerExtensionBudgetMs = 250;
		int crashRecoveryAutosaveSeconds = 15;
		bool onboardingCompleted = false;
		std::string importedSettingsSource;
		std::string lastSeenAppVersion;
		std::string skinId = "builtin.light";
		std::string iconVariant = "auto";
		std::string updateChannel = "stable";
		bool fileBrowserVisible = false;
		std::vector<SavedSearchProfile> savedSearchProfiles;
		std::vector<std::string> searchScopeHistory;
		std::vector<std::string> searchIncludePatternHistory;
	};

	struct ThemeSettings {
		int windowBackground = 0xF3F3F3;
		int windowForeground = 0x1A1A1A;
		int menuBackground = 0xFFFFFF;
		int menuForeground = 0x1A1A1A;
		int statusBackground = 0xEFEFEF;
		int statusForeground = 0x1A1A1A;
		int accent = 0x005FB8;
		int dialogBackground = 0xFFFFFF;
		int dialogForeground = 0x1A1A1A;
		int dialogButtonBackground = 0xE9EEF6;
		int dialogButtonForeground = 0x1A1A1A;
		int dialogBorder = 0xB5C3D6;
		int background = 0xFFFFFF;
		int foreground = 0x1A1A1A;
		int lineNumberBackground = 0xF2F2F2;
		int lineNumberForeground = 0x616161;
		int caretLineBackground = 0xF7FAFF;
		int selectionBackground = 0xCFE8FF;
		int selectionForeground = 0x000000;
		int comment = 0x6A9955;
		int keyword = 0x005FB8;
		int number = 0x9A3E9D;
		int stringColor = 0xB34100;
		int operatorColor = 0x1A1A1A;
	};

	void BuildUi();
	void BuildMenus();
	void BuildStatusBar();
	void BuildActions();
	void BuildTabs();
	void BuildFileBrowserDock();

	ScintillaEditBase *CreateEditor();
	ScintillaEditBase *CurrentEditor() const;
	ScintillaEditBase *EditorAt(int index) const;

	void NewTab();
	void OpenFile();
	void ReloadCurrentFile();
	bool SaveCurrentFile();
	bool SaveCurrentFileAs();
	bool CloseTabAt(int index);
	void CloseTab();
	void RebuildTabSwitchMenu(QMenu *menu);
	void UpdateTabTitle(ScintillaEditBase *editor);
	void UpdateWindowTitle();
	void UpdateCursorStatus();
	void UpdateStatusBarWidgetVisibility();
	void RefreshStatusBarDiagnostics(ScintillaEditBase *editor);
	void ScheduleStatusBarDiagnosticsRefresh(ScintillaEditBase *editor);
	void RecordFormatterStatus(
		const std::string &lexerName,
		const std::string &languageId,
		const QString &statusText);
	QString FormatterStatusTextForEditor(ScintillaEditBase *editor) const;
	void ApplyWorkspaceLayoutPreset(const std::string &presetId);

	void OnFind();
	void OnReplace();
	void OnFindInFiles();
	void OnCreateSessionTemplate(const std::string &templateId);
	void OnGoToLine();
	void OnFormatDocument();
	void OnToggleFileBrowser();
	void OnRefreshFileBrowser();
	void OnOpenFileBrowserRootFromCurrentFile();
	void OnGitStatus();
	void OnGitDiffCurrentFile();
	void OnGitStageCurrentFile();
	void OnGitUnstageCurrentFile();
	void OnGitBlameCurrentLine();
	void OnGitDiscardCurrentHunk();
	bool FormatEditorWithAvailableFormatter(
		ScintillaEditBase *editor,
		bool showUserMessages,
		bool *formattedApplied = nullptr);
	bool ShouldFormatOnSaveForLexer(const std::string &lexerName) const;
	std::string ResolveFormatterProfileForLanguage(
		const std::string &pathUtf8,
		const std::string &lexerName,
		const std::string &languageId) const;
	std::string ResolveProjectRootForPath(const std::string &pathUtf8) const;
	std::string ResolveProjectLanguageOverrideForPath(const std::string &pathUtf8) const;
	std::string ResolveProjectFormatterSettingsFilePath(const std::string &pathUtf8) const;
	void OnDisableSplitView();
	void OnEnableSplitVertical();
	void OnEnableSplitHorizontal();
	void OnToggleMinimap();
	void OnWorkspacePresetCoding();
	void OnWorkspacePresetWriting();
	void OnWorkspacePresetDebugging();
	void OnPreferences();
	void OnRunCommand();
	void OnCommandPalette();
	void OnMultiCursorAddCaretAbove();
	void OnMultiCursorAddCaretBelow();
	void OnMultiCursorAddNextMatch();
	void OnMultiCursorSelectAllMatches();
	void OnInsertSnippet();
	void OnImportSettings();
	void OnOpenHelpDocs();
	void OnOpenHelpWiki();
	void OnOpenTopRequestedFeatures();
	void OnReportBug();
	void OnRequestFeature();
	void OnExportCrashReportBundle();
	void OnCheckForUpdates();
	void OnAboutDialog();
	void OnOpenExtensionMarketplace();
	void OnRestartSafeMode();
	void OnInstallExtensionFromDirectory();
	void OnManageExtensions();
	void OnAutoDetectLanguage();
	void OnToggleLexerLock();
	void OnLspStartSession();
	void OnLspStopSession();
	void OnLspShowHover();
	void OnLspGoToDefinition();
	void OnLspShowDiagnostics();
	void OnLspShowDocumentSymbols();
	void OnLspRenameSymbol();
	void OnLspCodeActions();
	void OnLspInsertCompletionSnippet();
	void OnToggleFoldCurrent();
	void OnFoldAll();
	void OnUnfoldAll();
	void OnSetFoldModeSyntax();
	void OnSetFoldModeIndent();
	void OnSetFoldModeManual();
	void OnDebugToggleBreakpoint();
	void OnDebugRun();
	void OnDebugStop();
	void OnDebugStepInto();
	void OnDebugStepOver();
	void OnDebugStepOut();
	void OnDebugOpenPanel();
	void OnSetSkin(const std::string &skinId);
	void OnSetIconVariant(const std::string &iconVariant);
	void SetCurrentEditorManualLexer(const std::string &lexerName);
	void UpdateLanguageActionState();
	void UpdateSkinActionState();
	void UpdateIconVariantActionState();

	bool FindNextInEditor(ScintillaEditBase *editor, const std::string &needleUtf8, bool matchCase);
	int ReplaceAllInEditor(
		ScintillaEditBase *editor,
		const std::string &needleUtf8,
		const std::string &replacementUtf8,
		bool matchCase);

	std::string GetEditorText(ScintillaEditBase *editor) const;
	std::string GetSelectedText(ScintillaEditBase *editor) const;
	void SetEditorText(ScintillaEditBase *editor, const std::string &textUtf8);
	void SetEditorEolMode(ScintillaEditBase *editor, int eolMode);
	int DetectDominantEolMode(const std::string &textUtf8) const;
	void MaybeAutoCloseHtmlTag(ScintillaEditBase *editor, int ch);
	void MaybeAutoCloseDelimiterPair(ScintillaEditBase *editor, int ch);

	bool LoadFileIntoEditor(ScintillaEditBase *editor, const std::string &pathUtf8);
	bool SaveEditorToFile(ScintillaEditBase *editor, const std::string &pathUtf8);
	bool DecodeTextForEditor(const std::string &bytes, TextEncoding *encoding, std::string *utf8Text) const;
	std::string EncodeForWrite(
		const std::string &utf8Text,
		TextEncoding encoding,
		int eolMode) const;
	std::string NormalizeEol(const std::string &textUtf8, int eolMode) const;

	void LoadEditorSettings();
	void SaveEditorSettings() const;
	void ApplyEditorSettingsToAllEditors();
	void ApplyEditorSettings(ScintillaEditBase *editor);
	void ApplyTheme(ScintillaEditBase *editor);
	void ApplyChromeTheme();
	void ApplyLexerForPath(ScintillaEditBase *editor, const std::string &pathUtf8);
	void ApplyLexerByName(ScintillaEditBase *editor, const std::string &lexerName);
	void AutoDetectAndApplyLexer(
		ScintillaEditBase *editor,
		const std::string &pathUtf8,
		const std::string &contentUtf8,
		const char *trigger,
		bool force = false);
	void ApplyLexerStyles(ScintillaEditBase *editor, const std::string &lexerName);
	void ApplyFoldConfiguration(ScintillaEditBase *editor);
	void RecomputeIndentFoldLevels(ScintillaEditBase *editor);
	void UpdateFoldActionState();
	bool InsertSnippetIntoEditor(
		ScintillaEditBase *editor,
		const std::string &snippetTextUtf8,
		const std::string &sourceLabelUtf8);
	bool AdvanceSnippetTabStop(ScintillaEditBase *editor, bool reverse = false);
	void ClearSnippetSession(ScintillaEditBase *editor);
	void ToggleBreakpointAtLine(ScintillaEditBase *editor, int lineOneBased);
	void RefreshBreakpointMarkers(ScintillaEditBase *editor);
	bool EnsureDebugProcessStarted(const std::string &executablePathUtf8);
	bool SendDebugMiCommand(
		const std::string &commandUtf8,
		std::string *responseOut,
		int timeoutMs = 2000);
	void StopDebugProcess();
	void RefreshDebugWatchValues(std::vector<std::pair<std::string, std::string>> *valuesOut);
	std::vector<std::pair<std::string, std::string>> CollectDebuggerVariables();
	void ApplyDebuggerBreakpoints(ScintillaEditBase *editor);

	void EnsureConfigRoot();
	void EnsureBuiltInSkins();
	void EnsureThemeFile();
	void LoadTheme();
	void EnsureShortcutConfigFile();
	void LoadShortcutOverrides();
	void ApplyShortcuts();
	void SaveShortcutOverrides();
	void ReloadShortcuts();
	void OpenShortcutConfigFile();
	void ApplyShortcutProfilePreset(const std::string &profileId);
	void ImportShortcutProfile();
	void ExportShortcutProfile();
	void MaybeShowFirstRunOnboarding();
	void MaybeShowWhatsNewDialog();
	bool IsHeadlessPlatform() const;
	void OpenExternalLink(const QString &url, const QString &label);
	bool ImportSettingsFromSource(
		const std::string &sourceId,
		const std::string &sourcePathUtf8,
		QString *summaryOut);
	void InitializeLspServers();
	void StopLspSessionForEditor(ScintillaEditBase *editor);
	void InitializeExtensionsWithGuardrails();
	void NotifyExtensionUpdatesIfAvailable();
	void StartCrashRecoveryTimer();
	void StartAutoSaveTimer();
	bool AutoSaveEditorIfNeeded(ScintillaEditBase *editor, std::string *savedPathUtf8 = nullptr);
	int AutoSaveDirtyEditors(std::vector<std::string> *savedPathsUtf8 = nullptr);
	void SaveCrashRecoveryJournal() const;
	bool RestoreCrashRecoveryJournal();
	void ClearCrashRecoveryJournal() const;
	bool RestoreSession();
	void SaveSession() const;
	std::string DetermineProjectSessionRootFromOpenTabs() const;
	void ApplySplitViewModeFromSettings();
	void ApplyMinimapStateFromSettings();
	void SyncAuxiliaryEditorsToCurrentTab();
	void UpdateMinimapViewportHighlight();

	std::string ConfigRootPath() const;
	std::string SkinDirectoryPath() const;
	std::string SkinFilePathForId(const std::string &skinId) const;
	std::string SettingsFilePath() const;
	std::string ShortcutFilePath() const;
	std::string ThemeFilePath() const;
	std::string SessionFilePath() const;
	std::string CrashRecoveryJournalPath() const;
	std::string IconSvgPathForVariant(const std::string &iconVariant) const;
	void ApplyWindowIconFromSettings();
	std::string ResolveDefaultUpdateChannelFromInstall() const;
	std::string ResolveLocalExtensionMarketplaceIndexPath() const;
	std::string BuildCrashReportBundleJson();
	std::string CurrentEditorFilePathUtf8() const;
	std::string CurrentEditorDirectoryUtf8() const;
	std::string DetermineGitRepositoryRootUtf8(const std::string &startDirectoryUtf8) const;
	std::string RelativePathFromRepoRootUtf8(
		const std::string &repoRootUtf8,
		const std::string &absolutePathUtf8) const;
	bool RunGitCommand(
		const std::string &repoRootUtf8,
		const QStringList &arguments,
		QString *stdOut,
		QString *stdErr,
		int timeoutMs = 15000) const;
	void OpenFileFromFileBrowserIndex(const QModelIndex &index);
	void ShowFileBrowserContextMenu(const QPoint &pos);
	void ApplyFileBrowserNameFilter(const QString &filterText);
	void RefreshFileBrowserRoot(const QString &preferredRoot = QString());
	static QString EncodingLabel(TextEncoding encoding);
	static std::string ToUtf8(const QString &value);
	static QString ToQString(const std::string &value);

private:
	static constexpr const char *kAppName = "notepad-plus-plus-linux";
	static constexpr int kSplitModeDisabled = 0;
	static constexpr int kSplitModeVertical = 1;
	static constexpr int kSplitModeHorizontal = 2;
	static constexpr int kMinimapViewportIndicator = 31;

	QWidget *_centralHost = nullptr;
	QSplitter *_rootSplitter = nullptr;
	QSplitter *_editorSplit = nullptr;
	QTabWidget *_tabs = nullptr;
	ScintillaEditBase *_splitEditor = nullptr;
	ScintillaEditBase *_minimapEditor = nullptr;
	QLabel *_diagnosticsStatusLabel = nullptr;
	QLabel *_formatterStatusLabel = nullptr;
	QLabel *_languageStatusLabel = nullptr;
	QLabel *_encodingStatusLabel = nullptr;
	QLabel *_eolStatusLabel = nullptr;
	QLabel *_cursorStatusLabel = nullptr;
	QTimer *_statusDiagnosticsTimer = nullptr;
	ScintillaEditBase *_statusDiagnosticsPendingEditor = nullptr;
	QDockWidget *_fileBrowserDock = nullptr;
	QTreeView *_fileBrowserTree = nullptr;
	QFileSystemModel *_fileBrowserModel = nullptr;
	QProcess *_debugProcess = nullptr;

	struct ActiveSnippetSession {
		struct TabStopRange {
			std::int64_t start = 0;
			std::int64_t end = 0;
			int index = 0;
		};
		std::vector<TabStopRange> stops;
		size_t currentStop = 0;
		std::int64_t finalCursor = -1;
	};

	std::map<ScintillaEditBase *, EditorState> _editorStates;
	std::map<ScintillaEditBase *, std::uint64_t> _lspSessionByEditor;
	std::map<ScintillaEditBase *, int> _baselineDiagnosticCountByEditor;
	std::map<std::string, std::string> _formatterStatusByLanguage;
	std::map<ScintillaEditBase *, ActiveSnippetSession> _snippetSessions;
	std::map<ScintillaEditBase *, std::set<int>> _breakpointsByEditor;
	std::vector<std::string> _debugWatchExpressions;
	std::map<std::string, QAction *> _actionsById;
	EditorSettings _editorSettings;
	ThemeSettings _themeSettings;
	QJsonObject _shortcutOverrides;
	std::string _lastFindUtf8;
	std::string _lastRunCommandUtf8;
	std::string _lastRunWorkingDirUtf8;
	std::map<std::string, double> _extensionStartupEstimateMsById;
	std::map<std::string, double> _extensionManifestScanMsById;
	bool _safeModeNoExtensions = false;
	bool _hasPersistedSettings = false;
	bool _closingApplication = false;
	bool _suppressAutoCloseHandler = false;
	TabBarDoubleClickController _tabBarDoubleClickController;
	bool _applyingSnippetProgrammaticEdit = false;
	QTimer *_crashRecoveryTimer = nullptr;
	QTimer *_autoSaveTimer = nullptr;
	std::string _debugExecutablePathUtf8;

	npp::platform::LinuxPathService _pathService;
	npp::platform::LinuxFileSystemService _fileSystemService;
	npp::platform::LinuxProcessService _processService;
	npp::platform::LinuxDiagnosticsService _diagnosticsService;
	npp::platform::LinuxExtensionService _extensionService;
	npp::platform::LinuxLspClientService _lspService;
};
