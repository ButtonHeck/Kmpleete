#include "Kmpleete/Localization/localization_manager.h"
#include "Kmpleete/Localization/localization_translator.h"
#include "Kmpleete/Core/settings_document.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Filesystem/filesystem.h"
#include "Kmpleete/Base/exception.h"
#include "Kmpleete/Log/log.h"
#include "Kmpleete/Event/application_events.h"
#include "Kmpleete/Event/event_queue.h"

#include <iostream>


namespace Kmpleete
{
    namespace Localization
    {
        static constexpr auto SettingsEntryName = "LocalizationManager";
        static constexpr auto SettingsLocaleStr = "Locale";


        LocalizationManager::LocalizationManager(const String& initialMessagesPath /*= ""*/) noexcept
            : KMP_PROFILE_CONSTRUCTOR_START_BASE_CLASS()
              _localeGenerator()
            , _library(CreateUPtr<LocalizationLibrary>())
            , _currentLocale(std::locale().name())
            , _currentLocaleSid(ToStringID(_currentLocale))
            , _localeChangeRequest({ false, LocaleEnUTF8Keyword })
        {
            if (not initialMessagesPath.empty())
            {
                AddMessagesPath(initialMessagesPath);

                KMP_MB_UNUSED const auto engineDomainAdded = AddMessagesDomain(KMP_TR_DOMAIN_ENGINE);
                KMP_ASSERT(engineDomainAdded);
            }

            _SetLocale(LocaleEnUTF8Keyword);

            KMP_PROFILE_CONSTRUCTOR_END()
        }
        //--------------------------------------------------------------------------

        void LocalizationManager::SetLocaleChangeRequest(const LocaleStr& localeString) KMP_PROFILING(ProfileLevelMinor)
        {
            _localeChangeRequest.pending = true;
            _localeChangeRequest.newLocale = localeString;
        }}
        //--------------------------------------------------------------------------

        bool LocalizationManager::ProcessLocaleChangeRequest(RequestPasskey) KMP_PROFILING(ProfileLevelMinor)
        {
            if (not _localeChangeRequest.pending)
            {
                return false;
            }

            _localeChangeRequest.pending = false;
            SetLocale(_localeChangeRequest.newLocale);
            return true;
        }}
        //--------------------------------------------------------------------------

        bool LocalizationManager::SetLocale(const LocaleStr& localeString) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto localeSet = _SetLocale(localeString);
            if (localeSet)
            {
                Events::QueueEvent(CreateUPtr<Events::LocaleChangeEvent>(_currentLocale));
            }
        
            return localeSet;
        }}
        //--------------------------------------------------------------------------

        const LocaleStr& LocalizationManager::GetLocale() const noexcept
        {
            return _currentLocale;
        }
        //--------------------------------------------------------------------------

        const LocaleStrSID& LocalizationManager::GetLocaleSID() const noexcept
        {
            return _currentLocaleSid;
        }
        //--------------------------------------------------------------------------

        void LocalizationManager::AddMessagesPath(const String& path) KMP_PROFILING(ProfileLevelImportant)
        {
            _localeGenerator.add_messages_path(path);
        }}
        //--------------------------------------------------------------------------

        bool LocalizationManager::AddMessagesDomain(const DomainStr& domain) KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(_library);

            _localeGenerator.add_messages_domain(domain);
            _ImbueLocale();

            return _library->AddDictionary(domain);
        }}
        //--------------------------------------------------------------------------

        bool LocalizationManager::RemoveMessagesDomain(const DomainStr& domain) KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(_library);

            return _library->RemoveDictionary(domain);
        }}
        //--------------------------------------------------------------------------

        void LocalizationManager::SaveSettings(SettingsDocument& settings) const KMP_PROFILING(ProfileLevelImportant)
        {
            settings.StartSaveObject(SettingsEntryName);
            settings.SaveString(SettingsLocaleStr, _currentLocale);
            settings.EndSaveObject();
        }}
        //--------------------------------------------------------------------------

        void LocalizationManager::LoadSettings(SettingsDocument& settings) KMP_PROFILING(ProfileLevelImportant)
        {
            settings.StartLoadObject(SettingsEntryName);
            const auto localeStr = settings.GetString(SettingsLocaleStr, LocaleEnUTF8Keyword);
            _SetLocale(localeStr);
            settings.EndLoadObject();
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::Translate(const DomainStr& domain, const SourceStr& source, const SourceStrSID& sourceStoreSid /*= 0ULL*/) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            const auto translation = Functions::Translate(domain, source);
            const auto domainSid = ToStringID(KMP_SID_PARAM(domain));
            const auto sourceSid = sourceStoreSid == 0ULL ? ToStringID(KMP_SID_PARAM(source)) : sourceStoreSid;
            _library->Add(domainSid, sourceSid, translation);

            return translation;
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::Translate(const DomainStr& domain, const SourceStr& sourceSingular, const SourceStr& sourcePlural, int count) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            const auto translation = Functions::Translate(domain, sourceSingular, sourcePlural, count);
            const auto domainSid = ToStringID(KMP_SID_PARAM(domain));
            const auto sourceSingularSid = ToStringID(KMP_SID_PARAM(sourceSingular));
            const auto sourcePluralSid = ToStringID(KMP_SID_PARAM(sourcePlural));
            const auto& pluralityDispatcher = GetPluralityDispatcher(_currentLocale);
            const auto& pluralityCounts = pluralityDispatcher.GetPluralityDistinctCounts();
            for (const auto& [distinctCount, pluralityForm] : pluralityCounts)
            {
                const auto distinctTranslation = Functions::Translate(domain, sourceSingular, sourcePlural, distinctCount);
                _library->Add(domainSid, sourceSingularSid, sourcePluralSid, pluralityForm, distinctTranslation);
            }

            return translation;
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::TranslateCtx(const DomainStr& domain, const SourceStr& source, const ContextStr& context) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            const auto translation = Functions::TranslateCtx(domain, source, context);
            const auto domainSid = ToStringID(KMP_SID_PARAM(domain));
            const auto sourceSid = ToStringID(KMP_SID_PARAM(source));
            const auto contextSid = ToStringID(KMP_SID_PARAM(context));
            _library->Add(domainSid, sourceSid, contextSid, translation);

            return translation;
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::TranslateCtx(const DomainStr& domain, const SourceStr& sourceSingular, const SourceStr& sourcePlural, 
                                                         int count, const ContextStr& context) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            const auto translation = Functions::TranslateCtx(domain, sourceSingular, sourcePlural, count, context);
            const auto domainSid = ToStringID(KMP_SID_PARAM(domain));
            const auto sourceSingularSid = ToStringID(KMP_SID_PARAM(sourceSingular));
            const auto sourcePluralSid = ToStringID(KMP_SID_PARAM(sourcePlural));
            const auto contextSid = ToStringID(KMP_SID_PARAM(context));
            const auto& pluralityDispatcher = GetPluralityDispatcher(_currentLocale);
            const auto& pluralityCounts = pluralityDispatcher.GetPluralityDistinctCounts();
            for (const auto& [distinctCount, pluralityForm] : pluralityCounts)
            {
                const auto distinctTranslation = Functions::TranslateCtx(domain, sourceSingular, sourcePlural, distinctCount, context);
                _library->Add(domainSid, sourceSingularSid, sourcePluralSid, pluralityForm, contextSid, distinctTranslation);
            }

            return translation;
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationManager::Translation(const DomainStrSID& domainSid, const SourceStrSID& sourceSid) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            return _library->Get(domainSid, sourceSid);
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationManager::Translation(const DomainStrSID& domainSid, const SourceStrSID& sourceSidSingular, 
                                                               const SourceStrSID& sourceSidPlural, int count) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            const auto& pluralityDispatcher = GetPluralityDispatcher(_currentLocale);
            return _library->Get(domainSid, sourceSidSingular, sourceSidPlural, pluralityDispatcher.GetPluralityForm(count));
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::TranslationFormatted(const DomainStrSID& domainSid, const SourceStrSID& sourceSidSingular, 
                                                                 const SourceStrSID& sourceSidPlural, int count) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            return Functions::Format(Translation(domainSid, sourceSidSingular, sourceSidPlural, count), count);
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationManager::TranslationCtx(const DomainStrSID& domainSid, const SourceStrSID& sourceSidSingular, 
                                                                  const SourceStrSID& sourceSidPlural, int count, const ContextStrSID& contextSid) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            const auto& pluralityDispatcher = GetPluralityDispatcher(_currentLocale);
            return _library->Get(domainSid, sourceSidSingular, sourceSidPlural, pluralityDispatcher.GetPluralityForm(count), contextSid);
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::TranslationCtxFormatted(const DomainStrSID& domainSid, const SourceStrSID& sourceSidSingular, 
                                                                    const SourceStrSID& sourceSidPlural, int count, const ContextStrSID& contextSid) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            return Functions::Format(TranslationCtx(domainSid, sourceSidSingular, sourceSidPlural, count, contextSid), count);
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationManager::TranslationCtx(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, const ContextStrSID& contextSid) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            KMP_ASSERT(_library);

            return _library->Get(domainSid, sourceSid, contextSid);
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationManager::TranslationOrFallback(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, const TranslationStr& fallback) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto& translation = Translation(domainSid, sourceSid);
            return translation.empty() ? fallback : translation;
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationManager::TranslationCtxOrFallback(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, 
                                                                            const ContextStrSID& contextSid, const TranslationStr& fallback) const KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto& translation = TranslationCtx(domainSid, sourceSid, contextSid);
            return translation.empty() ? fallback : translation;
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::Translation(const DomainStr& domain, const SourceStr& source, const LocaleStr& localeString) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto translation = Functions::Translate(domain, source, _localeGenerator(localeString));
            return translation;
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::Translation(const DomainStr& domain, const SourceStr& sourceSingular, const SourceStr& sourcePlural, int count, const LocaleStr& localeString) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto translation = Functions::Translate(domain, sourceSingular, sourcePlural, count, _localeGenerator(localeString));
            return Functions::Format(translation, count);
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::TranslationCtx(const DomainStr& domain, const SourceStr& source, const ContextStr& context, const LocaleStr& localeString) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto translation = Functions::TranslateCtx(domain, source, context, _localeGenerator(localeString));
            return translation;
        }}
        //--------------------------------------------------------------------------

        TranslationStr LocalizationManager::TranslationCtx(const DomainStr& domain, const SourceStr& sourceSingular, const SourceStr& sourcePlural, int count, const ContextStr& context, const LocaleStr& localeString) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            const auto translation = Functions::TranslateCtx(domain, sourceSingular, sourcePlural, count, context, _localeGenerator(localeString));
            return Functions::Format(translation, count);
        }}
        //--------------------------------------------------------------------------

        void LocalizationManager::_ImbueLocale() const KMP_PROFILING(ProfileLevelMinor)
        {
            std::locale::global(_localeGenerator(_currentLocale));
            const auto locale = std::locale();
            std::cout.imbue(locale);
            std::cerr.imbue(locale);
            std::clog.imbue(locale);
        }}
        //--------------------------------------------------------------------------

        void LocalizationManager::_FillDictionary() KMP_PROFILING(ProfileLevelMinor)
        {
            Translate(KMP_TR_DOMAIN_ENGINE, "English");
            Translate(KMP_TR_DOMAIN_ENGINE, "Russian");
        }}
        //--------------------------------------------------------------------------

        bool LocalizationManager::_SetLocale(const LocaleStr& localeString) KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(_library);

            if (_currentLocale == localeString)
            {
                KMP_LOG_INFO("locale '{}' already set", localeString);
                return false;
            }

            try
            {
                const auto testLocale = localeString.empty() ? std::locale::classic() : std::locale(localeString);
                _currentLocale = testLocale.name();
                _currentLocaleSid = ToStringID(_currentLocale);
                std::setlocale(LC_ALL, _currentLocale.c_str());

                _library->SetLocale(_currentLocale);

                _ImbueLocale();
                _FillDictionary();

                KMP_LOG_INFO("set locale '{}'", _currentLocale);
                return true;
            }
            catch (KMP_MB_UNUSED const Exception& e)
            {
                KMP_LOG_ERROR("cannot set locale '{}' - {}", localeString, e.what());
                return false;
            }
        }}
        //--------------------------------------------------------------------------
    }
}