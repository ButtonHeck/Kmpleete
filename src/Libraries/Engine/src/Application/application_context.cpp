#include "Kmpleete/Application/application_context.h"
#include "Kmpleete/Application/application.h"
#include "Kmpleete/Filesystem/filesystem.h"


namespace Kmpleete
{
    /*static*/ String ApplicationContext::_applicationName;
    /*static*/ Filepath ApplicationContext::_applicationPath;
    /*static*/ Filepath ApplicationContext::_dataPath;
    /*static*/ Filepath ApplicationContext::_logPath;


    /*static*/
    const String& ApplicationContext::GetApplicationName() noexcept
    {
        return _applicationName;
    }
    //--------------------------------------------------------------------------

    /*static*/
    const Filepath& ApplicationContext::GetApplicationPath() noexcept
    {
        return _applicationPath;
    }
    //--------------------------------------------------------------------------

    /*static*/
    const Filepath& ApplicationContext::GetApplicationDataPath() noexcept
    {
        return _dataPath;
    }
    //--------------------------------------------------------------------------

    /*static*/
    const Filepath& ApplicationContext::GetApplicationLogPath() noexcept
    {
        return _logPath;
    }
    //--------------------------------------------------------------------------

    /*static*/
    void ApplicationContext::_Initialize(const ApplicationParameters& parameters)
    {
        _applicationName = parameters.applicationName;
        _applicationPath = Filesystem::GetCurrentFilepath();
        _dataPath = _applicationPath / "Data";
        _logPath = _applicationPath / "Logs";
    }
    //--------------------------------------------------------------------------
}