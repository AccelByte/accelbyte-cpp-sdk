// Copyright (c) 2026 AccelByte Inc.
// Licensed under the MIT License. See the LICENSE.md file in the repository root for details.

#include <accelbyte/SDK/Auth/JwtValidator.h>

#include "token_fixtures.h"

#include <gtest/gtest.h>

#include <atomic>
#include <thread>

using namespace accelbyte;

namespace {

// Fixed 2048-bit test keys (kid-1 signs most vectors); "now" is 1800000000.
constexpr int64_t kNow = 1800000000;
constexpr char const* kN1 = "ibWLcY2cC89FWFxGnCdXKYJxGCGTzcbQY_oReurvWfSelFHBUt3-9rHFQ7vjm8OceUZj1LzJR_xkRo8to7bGule4n96_hL-gNIQxnnWT-ghR_rMqyaqUzJFz7GxOcYnmQbFaqLIB4YcZiaS1nktlDVT60ogBw0zew0QFBsssDOfDY6y1sIgJSWx5gj9raizwxkEmCTvUYrVaV9_tCSGWBJpDA52VVXAEEtwPEjWhJLgXrK8wFyDD39FeZKugeJ_caRs6geXbxyHSz0mnO9ckdS-FQVCyBF-EKbBml7lsaBxdK8fBfI6bDAe9ErPnSq6p7XGmggr5acv3YffJXgJ8lQ";
constexpr char const* kN2 = "5TurlS9SvGWySsGUE0WZZwl8biFFQDigdYk7gVZbrbrXLwABXWfbEms302IkAZ4B9HQn7WV9TrHzYAB3AZxOfqG-ctzGA-I26Wo5WJyhodbZGNlwlipWy0ZpVt6D5PnGPiKULDoGOZ9afw6dERW7LCkBUSbNCE94CoCEmWkHua9fabiILzth-9E9A94JD7BTbIPcTDjP3oeyhFQupRw8UvcSD2UIS5cfmZhyPFhyQkyQetk7t-HBkeT0EOiS8HhnmQLAjzHi9TPYtfNelc05TNBZ31BHyI0KH1WH67kS-_KHqpbDm8ZD_nSX-73Q5j0eSujZRolIIMNTEkQiUaAcHw";
constexpr char const* kE  = "AQAB";

constexpr char const* kValid      = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTgwMDAwMDAwMH0.Fx2G0BB3BtXGxZXVe14lylLO6EjMh33gkWI6YXaZXhbRxZxNIOWrKpK6HhDDwkJvw_usjIshHlj7yDWD6eTd50F5srKmv4n2EqCjaXi-D7TDd-omgMC6RF0er0E8CbNlCCUZ2FY5wPtIdNPfhf_rcQmI-bOXV7T38x-o4g5vY4MZO3aVY_sy9MML2g43lFHGAFtp9Ap4qJ8XTJllEjKJWXvD2Ag0rIpHKch-2I8MnZDR9JJF0hKimZHh402_ZAOPdjJcdx3Kuk4N-EetKRIlLTW63SOKlRAWJLpB1_ZJIfPu9gPPKC2PSbru5kM0KWP-m_VaX-asb_SIjSOYG15-9g";
constexpr char const* kExpired    = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJleHAiOiAxNzk5OTkwMDAwLCAiaWF0IjogMTc5OTk4MDAwMH0.HzC9ty3mjj5wTitZiNQANG2o5hpIAsM2ge1s-gn8f4bXMT9u4SQjdft0cElxzXMCkcfLAnY-AzD34Fq9eejD1HpDmgqTWSSkLV3EK6DKAktNzrMCbsP6e1n3BGCvQpZq38p-55C4Wft546HfcKgICZoLOOuuyfNl3ZNkiGKx8zxx0aO4W7Vu34acRtoTdYg-KWzKd7pMBRwb2b4hyu4CWVpXYXrFN1Cg8OlZUtek-RdMY9Gy8bEdw2djjTs1nJieV8JsKnwvUV_uU3Bf6sT2bIJe7Q2rax34DXybVfF4IjC0SfAAlXbpKgeZRHhemlepGBCBeioSzPLoy8LjlCrhPw";
constexpr char const* kHs256      = "eyJhbGciOiAiSFMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTgwMDAwMDAwMCwgInN1YiI6ICJ1c2VyLTEifQ.ln05CBsjTns-rk9_fOmZa2ZlZ3sit9fAA3Gnp8D_OfasO5cj5spTS-eKQmHQLK2fraKFdWHPEKqj90cXsBB6bz85UUM61rvbXCg-3oFto8rgM2P6HqPURMH33mGIdH0IO7gKTNW1O3U3KyWEBiiNUNyub2Smvl8Qx-lCVu7AckQ";
constexpr char const* kBadSig     = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTgwMDAwMDAwMCwgInN1YiI6ICJ1c2VyLTEifQ.BIsQlTubgFQm3X5nkTt--sQ9R3HWAiH3KgQq6CWE8F8x0CANFaQpG168l9p6BqhO5bH8r-_s3aSLEV5AKa7mdtwxan5OA9PZgoMNOCmqLHkLmC3caZ01hYiG9g_gbuPpwKjEMWjpaRQGZCPdZvlq-AIMJCduh4jmvb8-HDYrKaW0OPa8ygQe3vG7Pakq77rHFrC8l65LogeT1KAD-VW1RPKmC7za8TFWrOWDIuJrGSK31F011t79ij938OGx1qEDZxY3aDV3s9A7ppE-hWX5RnSztPjiS9Fy_ZH-FOilkJjVqsP0p6_2g9ISvS4KvWAWXdM7uAGZxpzeIrFZaEEUzQ";
constexpr char const* kNoKid      = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCJ9.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTgwMDAwMDAwMCwgInN1YiI6ICJ1c2VyLTEifQ.PWg4NTVZPBFFO-gNR2jt9CCD6T6e6sKCNRB_tNrT12PFpAN3sT7Ft3xxC8Qh9VEcOZQR58k8zUWaVaFfaNrzLwyYX86jI3_Lv4rsQlgNjYD7JrQ4jJoHAeDS85NQp70TJD0rIAiP9u-zhFLmFJ1Gf7a1EO4dXfFtxS6YOwei44c3s0CvdzsxN40afvtmoaEDfrBRJHB_dFCCH6cBJcdmk-z4-RuJ7llb_B-La3mmr3LKLx4MTcm2GYN-XWUFziaGLh5leMyi8uC7kbqV1ox7gywH4LcSnEwNjhyXlVofas-WMg767N2sKyWQggq8SRIPdIs4wXr3PBDu5PT4uFdOBw";
constexpr char const* kNoExp      = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJpYXQiOiAxODAwMDAwMDAwfQ.I-atWaLMAKGwdrDLO3GO3wUZQwi6d2Keh_5gmEJGcxbPGYJ9WTbKDb_hHkdz1XaSHn3oG94YOEyEN_e2id7AyAEYa6U9svrCF6rU-JdkQ6IB5jeY-5TRihiwEqgK92V5-CwCudhkKN7tdcj8r6SpEu8lMI_l3lfCuQYlDb4fiQKzEoFxWGW2sQWAhOqEpvPp0uKfgYmY2U-HWPsvwTd9Pq3iFcocnaz2gvlvgFCyFiaeIEUAdE9yE_eyYhO5TkrPacz7ioy9FkVHWnV6lkEW6HCK3VqOwb8dtZA-lBGN-tpvSmJAFRVgBTdjn0f8LPzKxaKNMMcLSnbd7s_0xfeWsg";
constexpr char const* kFutureIat  = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTgwMDAwMDEwMH0.B3fBPdhL0RApij4JIPsaAqi_TNPR4eqj73SK8KqL9UGiDx8RwSUmx7oocR7sy7UjduWq0ob4aGD2QO6UX5XxEQsAMaExBl9oxxeqMrLYt_M6AdJTqpJyDFAJa6pPAlThayfRwlsxg379m9i1lkum9iKUZ9pGD6KsYkMEPkOVoEqxxM5MMS3oDygmEJHiGyCCm-nOcLjc1rNv6FG0PXTr9nW_7_Rsg3vs3pIX0GAlMeI8RnOy19Y0pc5NDiAFmAB8hfwWIyr8lL3hXQcYsMGWM_KEg0aQrxh61F66qanY5qvKvWH2XfIQyzqfOVzNtUk6pLgusVsFZLBvb9hcam9TBg";
constexpr char const* kNoIat      = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTEifQ.eyJleHAiOiAxODAwMDAzNjAwfQ.foQf7pCt-M6Y01dAGuffys_vSSNwArnoQsIiaJDBiXz5QMPTTkaUH8f5fR9dkJyB0nLZ3cxYnrx-1qpR1NCQfz2dCaoiiTH26ke8mxqECrw_wJCDzGsbaNPCRclhnelbjcKsjp8Ob3Xor-qxreV_8M9j1cvPATe7Mdyttpbbi742ogZ69mN4zDCoR6LE802x0hKzFHzIWkHL3WPp1gZcXd4zBrs2vkqC7CF9WfBvm_UcClMxcd6f9udlPRUJqfvu2ZMs1tP0t9Te37pX5W7makG2-79SwxzceeSTpTjeEjB25piKC5mo1hQDcFyv_afyws63ZLiFQJ1CZhFNVbuCyA";
constexpr char const* kKid2       = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTIifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTgwMDAwMDAwMCwgInN1YiI6ICJ1c2VyLTEifQ.YTFN8hs5O3jFA0p77PhoHwiDgqbrWfe_fT6yiUq7jxM2taCMMMOaA9u_00BgGYl0rezrtfeBxsZGBltCQvndptu8TPZM4XKgieFZvzdB9-uMYtEpYFBhayovoA1q1zdG0PKtfUAtqfd9VC9ktO-dciGZ10c7rnm68OXFDfMVkd0dFWQJSchjEulm3bYjEcm4kvDAlD9B55FDtYox7KiJ5ebgZiwvN3htXx5vTx4-k3CpRYsjo813sYmVYQr2a2RGSVq_GPeoNynAigI1WhnETVHMDhQOzJCX4V1yap5AE1EgY-TrLFvwgiVy1OEWcBZmbxtOnIxII9ZxQZI2J20yBQ";
constexpr char const* kUnknownKid = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLXgifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTgwMDAwMDAwMCwgInN1YiI6ICJ1c2VyLTEifQ.XwkNUz07VOM59WY5akelWKVIdHGkt2ScHaSqdGB_RKNUZGzzakXmmINvMQC_kLbeXzR9yO58urtcrkXkXxIZqeBlV1xN2uYh29_i6kSvqROj2urXUXMW_jTPCUe_hZgF3INjWBVFzEx-T-yPTMgSk5jRCS87fPhz7FORqgP0pI6tCSuj3Nhq_0S3CmwJ6DexLOEDs09wtZ84ybycHRoKADh_YY327PIWVah0n8C70ge7j8W5Y2ZNxx_ASwiypdAcRfCOfDzbNGm-HN-Gv57lZBU4oBysre9i9iR7mQ4ZokfzKXQJkaQ-DFs7dSUNBPG80WE3ZNTSL8qQG_jmc8fXdA";

struct Rig {
    std::shared_ptr<JwksCache> cache{std::make_shared<JwksCache>()};
    std::atomic<int>           fetches{0};
    std::vector<JsonWebKey>    keys{{"kid-1", kN1, kE}, {"kid-2", kN2, kE}};

    auto validator() -> JwtValidator {
        return JwtValidator{cache, [this]() -> Expected<std::vector<JsonWebKey>, Error> {
            ++fetches;
            return keys;
        }, []() -> int64_t { return kNow; }};
    }
};

auto kind_of(Expected<JwtClaims, JwtFailure> const& r) -> JwtFailureKind {
    return r.error().kind;
}

} // namespace

TEST(JwtValidator, AcceptsAValidTokenAndReturnsTheClaims) {
    Rig rig;
    auto r = rig.validator().validate(kValid);
    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r.value().exp, kNow + 3600);
    ASSERT_TRUE(r.value().iat.has_value());
    EXPECT_EQ(*r.value().iat, kNow);
}

TEST(JwtValidator, RejectsEachFailureWithItsKind) {
    Rig rig;
    auto v = rig.validator();
    EXPECT_EQ(kind_of(v.validate("not-a-jwt")), JwtFailureKind::MalformedJwt);
    EXPECT_EQ(kind_of(v.validate("a.b.c.d")), JwtFailureKind::MalformedJwt);
    EXPECT_EQ(kind_of(v.validate(kHs256)), JwtFailureKind::AlgorithmMismatch);
    EXPECT_EQ(kind_of(v.validate(kNoKid)), JwtFailureKind::MalformedJwt);
    EXPECT_EQ(kind_of(v.validate(kBadSig)), JwtFailureKind::SignatureMismatch);
    EXPECT_EQ(kind_of(v.validate(kNoExp)), JwtFailureKind::MalformedJwt);
    EXPECT_EQ(kind_of(v.validate(kExpired)), JwtFailureKind::TokenExpired);
    EXPECT_EQ(kind_of(v.validate(kFutureIat)), JwtFailureKind::ClockSkewViolation);
}

TEST(JwtValidator, AnAbsentIatSkipsTheSkewCheck) {
    Rig rig;
    EXPECT_TRUE(rig.validator().validate(kNoIat).has_value());
}

TEST(JwtValidator, TheAlgorithmIsCheckedBeforeAnyKeyIsFetched) {
    Rig rig;
    EXPECT_FALSE(rig.validator().validate(kHs256).has_value());
    EXPECT_EQ(rig.fetches.load(), 0);
}

TEST(JwtValidator, KeysAreCachedForTheProcess_AndAKidMissFetchesOnceMore) {
    Rig rig;
    auto v = rig.validator();
    EXPECT_TRUE(v.validate(kValid).has_value());
    EXPECT_TRUE(v.validate(kValid).has_value());
    EXPECT_TRUE(v.validate(kKid2).has_value());
    EXPECT_EQ(rig.fetches.load(), 1);  // both kids came with the first fetch

    auto unknown = v.validate(kUnknownKid);
    ASSERT_FALSE(unknown.has_value());
    EXPECT_EQ(unknown.error().kind, JwtFailureKind::KeyUnavailable);
    EXPECT_EQ(rig.fetches.load(), 2);  // one re-fetch, then rejected
}

TEST(JwtValidator, AFailedFetchIsKeyUnavailable) {
    auto cache = std::make_shared<JwksCache>();
    JwtValidator v{cache, []() -> Expected<std::vector<JsonWebKey>, Error> {
        Error err;
        err.message = "boom";
        return unexpected(err);
    }, []() -> int64_t { return kNow; }};
    auto r = v.validate(kValid);
    ASSERT_FALSE(r.has_value());
    EXPECT_EQ(r.error().kind, JwtFailureKind::KeyUnavailable);
}

TEST(JwtValidator, ConcurrentFirstLookupsShareOneFetch) {
    Rig rig;
    auto v = rig.validator();
    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i) {
        threads.emplace_back([&]() { EXPECT_TRUE(v.validate(kValid).has_value()); });
    }
    for (auto& t : threads) {
        t.join();
    }
    EXPECT_EQ(rig.fetches.load(), 1);
}

TEST(Jwks, ParseKeepsOnlyRsaSigningKeysWithAKidAndNeverFiltersOnAlg) {
    std::string const n{kN1};
    auto entry = [&n](std::string const& fields, std::string const& with_key = "") {
        return R"({"kty":"RSA",)" + fields + R"("n":")" + n + R"(","e":"AQAB"})" + with_key;
    };
    std::string const doc = R"({"keys":[)"
        + entry(R"("use":"sig","kid":"a",)") + ","
        + entry(R"("use":"enc","kid":"b",)") + ","
        + R"({"kty":"EC","use":"sig","kid":"c"},)"
        + entry(R"("use":"sig",)") + ","
        + entry(R"("use":"sig","kid":"d","alg":"RS512",)") + "]}";
    auto keys = parse_jwks(doc);
    ASSERT_EQ(keys.size(), 2u);
    EXPECT_EQ(keys[0].kid, "a");
    EXPECT_EQ(keys[1].kid, "d");
    EXPECT_TRUE(parse_jwks("not json").empty());
}

TEST(JwtValidator, ValidateClaimsReturnsTheFullPayload) {
    auto const& jwks = token_fixtures::fixtures().at("jwks").at("keys").at(0);
    JsonWebKey const key{jwks.at("kid").get<std::string>(), jwks.at("n").get<std::string>(), jwks.at("e").get<std::string>()};
    JwtValidator v{std::make_shared<JwksCache>(), [key]() -> Expected<std::vector<JsonWebKey>, Error> {
        return std::vector<JsonWebKey>{key};
    }};
    auto r = v.validate_claims(token_fixtures::jwt("wildcard_grant"));
    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r.value().namespace_name, "testns");
    EXPECT_EQ(r.value().subject, "user-0001");
    ASSERT_EQ(r.value().permissions.size(), 1u);
    EXPECT_EQ(r.value().permissions[0].action, 6);
    // The login-token path is unchanged: only exp and iat.
    auto plain = v.validate(token_fixtures::jwt("wildcard_grant"));
    ASSERT_TRUE(plain.has_value());
    EXPECT_EQ(plain.value().exp, 4102444800LL);

    auto bad = v.validate_claims(token_fixtures::jwt("bad_signature"));
    ASSERT_FALSE(bad.has_value());
    EXPECT_EQ(bad.error().kind, JwtFailureKind::SignatureMismatch);
}

// Keys and tokens signed with a third 2048-bit key (kid-3): exp / iat that are not integers in the int64 range.
constexpr char const* kN3 = "x7o-gJw5T61i5Wc0kKQGk66Gbbd2DSX2FQA_flg-p_VDiHpi0CKK9QnTpJFzlX2lOb6WWhWqUS687lyxRjJjoCx9gXhzgqipmsOTc33xwQ6sJUakNd4ntr6zPy_NjVh2zXNCJNJNcToPJs2FYzJJuei0fxpMbQfXpyTTGvJgs-T69w7EksAy9tTCXxS9dKJkCBilKBaqf6GlbkXjAlJa7PN3ZN6tpgGSHQ9Yw8UczGNQSKrtY6FoCcZeBFquLjImgYZTjA5C10WscZPf2qwQnx6dqvZ16b-I4SdAEAxIwslAt0K_ScOPUpfovNH7TCEyI8Vi6Jx92VWySJQMUmFjYw";
constexpr char const* kExpFloat = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTMifQ.eyJleHAiOiAxZTMwLCAiaWF0IjogMTgwMDAwMDAwMH0.tWO3erVB-DN0Evv9yMSKFGZs8bkIPon2yH1afCb96QL4HQ87jC4b8MZIxWpD_1Djq0abfC8W4LkoE8ulDhoRz2kuTe-3STXDnCFSazgcOpRBtsBMJC_lN7etgvSWky8ptRL07MTaKqz03F6U0aKOuLrAy5QF4okYlVjcWjjQgBnjBf8quQaysR4NabJTlnD9tcEZUNLTjw27iBKyYhUOb2C0R5cv9PWY7JbEZ_LFKMRZ7Nt5E0jugxGj9k4cQ_ie0l9wsj7RM2x-IkzuJkdurHgJO46_-2D4q0qcDdgL68vow5KdmdeK5IuzqRfOZccBh6GUqACQ3aAsRK-MKtQd6g";
constexpr char const* kExpHugeUnsigned = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTMifQ.eyJleHAiOiAxODQ0Njc0NDA3MzcwOTU1MTYxNSwgImlhdCI6IDE4MDAwMDAwMDB9.Fn_myqTVbXSOb6Ay__K0uFO6SRg1TuUCXUylGdzBT-PPZjnyvuofKuuL-NENjOcLj5kB7MZbvTJ21AL5cl7WfNbBpxBkqj8jcR12_ek2f8J6AVY5zMYdWq6fKfkPyYcmCb2qflHdlqeb6wD10JygMAze02wMKae8hvfYm0HrzmDtHZ652fd0j5p6aW2Zmr12op-iU056k2-vAY56UjLBSpI1wQXRNjvgfj94nsmBKEkbwhgiGxSdCf6-sUlsyagRPFrss5Dla_gs9Mg3BDMZt4LY08QAb6vbtiIQHKpS2uWIErb0dSA0lHRtiGThfJDUmbmE3TdDClxAqVgbyIYPjg";
constexpr char const* kIatFloat = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTMifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMWUzMH0.JZJHueG38tXDLEYgvOZ6bTa_LAB4NhfW8VET7neaM9Dy4gtyGVC2It9_vJMuHAHd7_T6aPadludDun1iOnaHJZEyIcyYmFzVy28GO18zvX_NmpLBxFjiDPRZVZAQM2dIAolkI17_1olRntRScnFDjhlEYDbIXPWuiZ1f_9n8O0dRB9x911eyVSQ6kX-Sb5JK3FAKUCO82DRZP040Re64HRv0XA9-1xFdZJO_yw1O1bXouLaUXj1A9VVG-CsnC40zYP1U57p7Ssg6apuNJ_qwWrwtaAS7VfZVLVjwy8zNBQ27hLSsHeu0-7YlqFbjIHOEW7YIHLmmFg_8em3e3HghuQ";
constexpr char const* kIatHugeUnsigned = "eyJhbGciOiAiUlMyNTYiLCAidHlwIjogIkpXVCIsICJraWQiOiAia2lkLTMifQ.eyJleHAiOiAxODAwMDAzNjAwLCAiaWF0IjogMTg0NDY3NDQwNzM3MDk1NTE2MTV9.g31UXG-9US_l-u1KdNXpb-Daaz5A7m8oLiheK0hada8hX9qnFXKxgze_HNP1dhI_4EqL5y8nty0JrW1kJFAaPDr0b9SdQP97kfGEFhuYQKeqptuA6AzK3zC7czMc7IUea-u6SEyYA8HdItK7l0KpRDzkiv7rEPc3ETgRkBSPv2SHe3E11nKo3Bk02CVCmyCdQbxCuedVvrAFBe0McDlKg1e0QSwajCEdNRhPXBGg1sIh9p7sbndsYVoMSyvwFMJphTiMSG10nOf2doEEPKdooBvcF4q6ujQRocyePC0upJr-fv08pYBMfM8zCrK1JE02wfzKq1viqvjywKd-J7tbNw";

TEST(JwtValidator, ExpAndIatMustBeIntegersInTheInt64Range) {
    JwtValidator v{std::make_shared<JwksCache>(), []() -> Expected<std::vector<JsonWebKey>, Error> {
        return std::vector<JsonWebKey>{{"kid-3", kN3, kE}};
    }, []() -> int64_t { return kNow; }};
    for (auto const* token : {kExpFloat, kExpHugeUnsigned, kIatFloat, kIatHugeUnsigned}) {
        auto r = v.validate(token);
        ASSERT_TRUE(r.has_error());
        EXPECT_EQ(r.error().kind, JwtFailureKind::MalformedJwt);
    }
}

TEST(Jwks, AKeyUnder2048BitsIsNeverLoaded) {
    auto keys = parse_jwks(std::string{R"({"keys":[{"kty":"RSA","use":"sig","kid":"big","n":")"} + kN3
        + R"(","e":"AQAB"},{"kty":"RSA","use":"sig","kid":"small","n":"AQAB","e":"AQAB"}]})");
    ASSERT_EQ(keys.size(), 1u);
    EXPECT_EQ(keys[0].kid, "big");
}
