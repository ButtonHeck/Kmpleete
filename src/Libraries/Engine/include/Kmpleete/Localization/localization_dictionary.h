#pragma once

#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Profile/profiler.h"


namespace Kmpleete
{
    namespace Localization
    {
        //! Localization storage class, responsible for storing all kind of translations for
        //! a dedicated domain. Storage structures for translations are implemented as
        //! maps (source identifier as a key) of actual translations.
        //! Although it is not prohibited to use this class as is, dictionary is supposed
        //! to be used as a delegate for LocalizationLibrary class
        //! @see LocalizationLibrary
        class KMP_API LocalizationDictionary
        {
            KMP_PROFILE_CONSTRUCTOR_DECLARE()
            KMP_DISABLE_COPY_MOVE(LocalizationDictionary)

        public:
            explicit LocalizationDictionary(const DomainStrSID& domain) noexcept;
            ~LocalizationDictionary() = default;

            KMP_NODISCARD const DomainStrSID& GetDomain() const noexcept;
            void Clear() noexcept;

            void Add(const SourceStrSID& sourceSid, const TranslationStr& translation);
            void AddPlural(const SourceStrSID& sourceSid, PluralityForm pluralityForm, const TranslationStr& translation);
            void AddCtx(const SourceStrSID& sourceSid, const TranslationStr& translation);
            void AddPluralCtx(const SourceStrSID& sourceSid, PluralityForm pluralityForm, const TranslationStr& translation);

            KMP_NODISCARD const TranslationStr& Get(const SourceStrSID& sourceSid);
            KMP_NODISCARD const TranslationStr& GetPlural(const SourceStrSID& sourceSid, PluralityForm pluralityForm);
            KMP_NODISCARD const TranslationStr& GetCtx(const SourceStrSID& sourceSid);
            KMP_NODISCARD const TranslationStr& GetPluralCtx(const SourceStrSID& sourceSid, PluralityForm pluralityForm);

        private:
            using TranslationMap = HashMap<SourceStrSID, TranslationStr>;
            using PluralTranslations = Array<TranslationStr, PluralityFormCount>;
            using TranslationPluralMap = HashMap<SourceStrSID, PluralTranslations>;

        private:
            const DomainStrSID _domain;
            TranslationMap _translationMap;
            TranslationMap _translationCtxMap;
            TranslationPluralMap _translationPluralMap;
            TranslationPluralMap _translationCtxPluralMap;
        };
        //--------------------------------------------------------------------------
    }
}