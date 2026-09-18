#ifndef FILEMANAGERCONCEPTS_H
#define FILEMANAGERCONCEPTS_H

#include <QFileInfo>

#include "draupnir/files/concepts/FileConcept.h"
#include "draupnir/utils/template_detectors.h"

namespace Draupnir::Files
{

template<AbstractFileBased>
class SingleFileManagerTemplate;

namespace FileManager
{

template<class Candidate>
concept CanHaveMultipleFilesOpened =
    draupnir::utils::is_template_base_of_v<Draupnir::Files::SingleFileManagerTemplate, Candidate>;

template<class Candidate>
concept HasNewFileMethod = requires(Candidate manager) {
    { manager.newFile() } -> std::same_as<void>;
};

template<class Candidate>
concept HasOpenFileMethod = requires(Candidate manager, QFileInfo fileInfo) {
    { manager.openFile(fileInfo) } -> std::same_as<void>;
};

template<class Candidate>
concept HasOpenFilesMethod = requires(Candidate manager, QFileInfoList fileInfoList) {
    { manager.openFiles(fileInfoList) } -> std::same_as<void>;
};

template<class Manager>
concept HasCloseCurrentFileMethod = requires(Manager manager) {
    { manager.closeCurrentFile() } -> std::same_as<void>;
};

template<class Manager>
concept HasIsCurrentFileSavedMethod = requires(Manager manager) {
    { manager.isCurrentFileSaved() } -> std::same_as<bool>;
};

template<class Manager>
concept HasHasNothingOpenedMethod = requires(Manager manager) {
    { manager.hasNothingOpened() } -> std::same_as<bool>;
};

} // namespace Fraupnir::Files::FileManager

template<class Candidate>
concept FileManagerConcept =
    FileManager::HasNewFileMethod<Candidate>;

} // namespace Draupnir::Files

#endif // FILEMANAGERCONCEPTS_H
