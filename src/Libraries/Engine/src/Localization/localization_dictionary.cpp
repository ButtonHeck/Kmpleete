#include "Kmpleete/Localization/localization_dictionary.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Log/log.h"


namespace Kmpleete
{
    namespace Localization
    {
        LocalizationDictionary::LocalizationDictionary(const DomainStrSID& domain) noexcept
            : KMP_PROFILE_CONSTRUCTOR_START_BASE_CLASS()
              _domain(domain)
        {
            KMP_PROFILE_CONSTRUCTOR_END()
        }
        //--------------------------------------------------------------------------

        const DomainStrSID& LocalizationDictionary::GetDomain() const noexcept
        {
            return _domain;
        }
        //--------------------------------------------------------------------------

        void LocalizationDictionary::Clear() noexcept
        {
            _translationMap.clear();
            _translationCtxMap.clear();
            _translationPluralMap.clear();
            _translationCtxPluralMap.clear();
        }
        //--------------------------------------------------------------------------


        void LocalizationDictionary::Add(const SourceStrSID& sourceSid, const TranslationStr& translation) KMP_PROFILING(ProfileLevelImportant)
        {
            if (_translationMap.contains(sourceSid))
            {
                if (_translationMap[sourceSid] != translation)
                {
                    KMP_LOG_WARN("\"{}\" possible duplicate \"{}\"", _domain, sourceSid);
                }
            }
            else
            {
                _translationMap.insert(std::make_pair(sourceSid, translation));
            }
        }}
        //--------------------------------------------------------------------------

        void LocalizationDictionary::AddPlural(const SourceStrSID& sourceSid, PluralityForm pluralityForm, const TranslationStr& translation) KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(pluralityForm >= PluralityFormSingular && pluralityForm < PluralityFormCount);

            const auto isPluralSourceAdded = _translationPluralMap.contains(sourceSid);
            if (isPluralSourceAdded && 
                not _translationPluralMap[sourceSid][pluralityForm].empty() &&
                _translationPluralMap[sourceSid][pluralityForm] != translation)
            {
                KMP_LOG_WARN("\"{}\" possible duplicate \"{}\" (plural form \"{}\")", _domain, sourceSid, static_cast<int>(pluralityForm));
                return;
            }

            if (not isPluralSourceAdded)
            {
                PluralTranslations pluralTranslations;
                pluralTranslations[pluralityForm] = translation;
                _translationPluralMap.insert(std::make_pair(sourceSid, pluralTranslations));
            }
            else
            {
                _translationPluralMap[sourceSid][pluralityForm] = translation;
            }
        }}
        //--------------------------------------------------------------------------

        void LocalizationDictionary::AddCtx(const SourceStrSID& sourceSid, const TranslationStr& translation) KMP_PROFILING(ProfileLevelImportant)
        {
            if (_translationCtxMap.contains(sourceSid))
            {
                if (_translationCtxMap[sourceSid] != translation)
                {
                    KMP_LOG_WARN("\"{}\" possible contexted duplicate \"{}\"", _domain, sourceSid);
                }
            }
            else
            {
                _translationCtxMap.insert(std::make_pair(sourceSid, translation));
            }
        }}
        //--------------------------------------------------------------------------

        void LocalizationDictionary::AddPluralCtx(const SourceStrSID& sourceSid, PluralityForm pluralityForm, const TranslationStr& translation) KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(pluralityForm >= PluralityFormSingular && pluralityForm < PluralityFormCount);

            const auto isContextedPluralSourceAdded = _translationCtxPluralMap.contains(sourceSid);
            if (isContextedPluralSourceAdded &&
                not _translationCtxPluralMap[sourceSid][pluralityForm].empty() &&
                _translationCtxPluralMap[sourceSid][pluralityForm] != translation)
            {
                KMP_LOG_WARN("\"{}\" possible contexted duplicate \"{}\" (plural form \"{}\")", _domain, sourceSid, static_cast<int>(pluralityForm));
                return;
            }

            if (not isContextedPluralSourceAdded)
            {
                PluralTranslations pluralTranslations;
                pluralTranslations[pluralityForm] = translation;
                _translationCtxPluralMap.insert(std::make_pair(sourceSid, pluralTranslations));
            }
            else
            {
                _translationCtxPluralMap[sourceSid][pluralityForm] = translation;
            }
        }}
        //--------------------------------------------------------------------------


        const TranslationStr& LocalizationDictionary::Get(const SourceStrSID& sourceSid) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            return _translationMap[sourceSid];
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationDictionary::GetPlural(const SourceStrSID& sourceSid, PluralityForm pluralityForm) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            KMP_ASSERT(pluralityForm >= PluralityFormSingular && pluralityForm < PluralityFormCount);

            return _translationPluralMap[sourceSid][pluralityForm];
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationDictionary::GetCtx(const SourceStrSID& sourceSid) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            return _translationCtxMap[sourceSid];
        }}
        //--------------------------------------------------------------------------

        const TranslationStr& LocalizationDictionary::GetPluralCtx(const SourceStrSID& sourceSid, PluralityForm pluralityForm) KMP_PROFILING(ProfileLevelMinorVerbose)
        {
            KMP_ASSERT(pluralityForm >= PluralityFormSingular && pluralityForm < PluralityFormCount);

            return _translationCtxPluralMap[sourceSid][pluralityForm];
        }}
        //--------------------------------------------------------------------------
    }
}