#include "Kmpleete/Localization/localization_library.h"
#include "Kmpleete/Localization/localization_dictionary.h"
#include "Kmpleete/Log/log.h"


namespace Kmpleete
{
    namespace Localization
    {
        static const auto NoTranslation = TranslationStr("");


        LocalizationLibrary::LocalizationLibrary() noexcept
            : KMP_PROFILE_CONSTRUCTOR_START_BASE_CLASS()
              _currentLocaleSid(SidTrInvalidLocale)
        {
            KMP_PROFILE_CONSTRUCTOR_END()
        }
        //--------------------------------------------------------------------------

        void LocalizationLibrary::SetLocale(const LocaleStrSID& localeSid) noexcept KMP_PROFILING(ProfileLevelImportant)
        {
            if (_currentLocaleSid != localeSid)
            {
                _currentLocaleSid = localeSid;
                for (auto& [domain, dictionary] : _dictionaryMap)
                {
                    if (dictionary)
                    {
                        dictionary->Clear();
                    }
                }
            }
        }}
        //--------------------------------------------------------------------------

        void LocalizationLibrary::SetLocale(const LocaleStr& locale) noexcept KMP_PROFILING(ProfileLevelImportant)
        {
            SetLocale(ToStringID(KMP_SID_PARAM(locale)));
        }}
        //--------------------------------------------------------------------------

        bool LocalizationLibrary::AddDictionary(const DomainStrSID& domainSid) KMP_PROFILING(ProfileLevelImportant)
        {
            if (_dictionaryMap.contains(domainSid))
            {
                KMP_LOG_WARN("already contains domainSID '{}'", domainSid);
                return false;
            }

            _dictionaryMap.insert(std::make_pair(domainSid, CreateUPtr<LocalizationDictionary>(domainSid)));
            return true;
        }}
        //--------------------------------------------------------------------------

        bool LocalizationLibrary::AddDictionary(const DomainStr& domain) KMP_PROFILING(ProfileLevelImportant)
        {
            const auto domainSid = ToStringID(KMP_SID_PARAM(domain));
            if (_dictionaryMap.contains(domainSid))
            {
                KMP_LOG_WARN("already contains domain '{}'", domain);
                return false;
            }

            return AddDictionary(domainSid);
        }}
        //--------------------------------------------------------------------------

        bool LocalizationLibrary::RemoveDictionary(const DomainStrSID& domainSid) noexcept KMP_PROFILING(ProfileLevelImportant)
        {
            if (_dictionaryMap.contains(domainSid))
            {
                _dictionaryMap.erase(domainSid);
                return true;
            }
        
            return false;
        }}
        //--------------------------------------------------------------------------

        bool LocalizationLibrary::RemoveDictionary(const DomainStr& domain) noexcept KMP_PROFILING(ProfileLevelImportant)
        {
            return RemoveDictionary(ToStringID(KMP_SID_PARAM(domain)));
        }}
        //--------------------------------------------------------------------------


        void LocalizationLibrary::Add(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, const TranslationStr& translation) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    dictionary->Add(sourceSid, translation);
                }
            }
        }}
        //--------------------------------------------------------------------------

        void LocalizationLibrary::AddPlural(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, PluralityForm pluralityForm, const TranslationStr& translation) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    dictionary->AddPlural(sourceSid, pluralityForm, translation);
                }
            }
        }}
        //--------------------------------------------------------------------------

        void LocalizationLibrary::AddCtx(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, const TranslationStr& translation) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    dictionary->AddCtx(sourceSid, translation);
                }
            }
        }}
        //--------------------------------------------------------------------------

        void LocalizationLibrary::AddPluralCtx(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, PluralityForm pluralityForm, const TranslationStr& translation) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    dictionary->AddPluralCtx(sourceSid, pluralityForm, translation);
                }
            }
        }}
        //--------------------------------------------------------------------------


        const TranslationStr& LocalizationLibrary::Get(const DomainStrSID& domainSid, const SourceStrSID& sourceSid) const KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    return dictionary->Get(sourceSid);
                }
            }

            return NoTranslation;
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationLibrary::GetPlural(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, PluralityForm pluralityForm) const KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    return dictionary->GetPlural(sourceSid, pluralityForm);
                }
            }

            return NoTranslation;
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationLibrary::GetCtx(const DomainStrSID& domainSid, const SourceStrSID& sourceSid) const KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    return dictionary->GetCtx(sourceSid);
                }
            }

            return NoTranslation;
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationLibrary::GetPluralCtx(const DomainStrSID& domainSid, const SourceStrSID& sourceSid, PluralityForm pluralityForm) const KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            const auto dictionaryIter = _dictionaryMap.find(domainSid);
            if (dictionaryIter != _dictionaryMap.cend())
            {
                auto& dictionary = dictionaryIter->second;
                if (dictionary)
                {
                    return dictionary->GetPluralCtx(sourceSid, pluralityForm);
                }
            }

            return NoTranslation;
        }}
        //--------------------------------------------------------------------------
    }
}